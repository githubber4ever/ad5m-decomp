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

// AlibabaCloud::OSS::Json (bundled jsoncpp) TU, -O0 -std=gnu++11
// -fno-exceptions (42 file=-bound library rows in
// rebrew-functions.toml: 2 EXACT 0x00339a00/0x00339af8, 40 RELOC;
// 38 ADDRESS: anchors here + 4 InRange instantiations bound by
// bare-VA comment). Non-PIC twin
// of lib_batch9_oss_jsoncpp.cpp (-fPIC subset); do not merge across the
// PIC boundary, and do not merge -O0 with -O2 Qt TUs. No first-party rows.
// TU layout (consolidation review): class-owned sections inside the
// namespace in stock VA order — Reader 0x00336078..0x003360a4,
// OurReader 0x0033890c..0x00338938, ValueIteratorBase/Const/Iterator
// 0x003399e0..0x00339e70, Value 0x0033a180..0x0033cecc, PathArgument
// 0x0033da38..0x0033da60, StyledWriter/StreamWriter/Built 0x0033f6e8..
// 0x00340f64, StreamWriterBuilder 0x003413a4, InRange
// 0x00341b50..0x00341c64, CharReader::Factory 0x00341d98,
// Reader::ErrorInfo/StructuredError 0x00341eb8..0x00341f0c,
// OurReader::ErrorInfo/StructuredError 0x00341f28..0x00341f7c
// (one section per owner class, strict VA order; the InRange
// template def immediately precedes its instantiations).
// The five free-function bodies at EOF (0x00333d38 getDecimalPoint,
// 0x0033d248 IsIntegral, 0x0033e218/0x0033e23c valueToString,
// 0x0033ea10 valueToQuotedString) are deliberately out of VA order
// and stay after the namespace close: their qualified definitions
// (AlibabaCloud::OSS::Json::getDecimalPoint etc., required by
// rebrew's textual anchor-name check) are illegal inside the
// namespace ("explicit qualification in declaration", verified),
// and unqualified spellings inside fail that check and skip the
// rows. Flags/bodies/annotations unchanged; -O0 non-PIC only.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): 42
// file=-bound LIBRARY rows here (2 EXACT + 40 RELOC, 1528B, note
// "jsoncpp (embedded in aliyun-oss-cpp-sdk)", -O0 non-PIC; zero
// FUNCTION rows -- AlibabaCloud::OSS::Json::* is third-party
// jsoncpp, never first-party). Toolchain-archive probes
// (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a 5/96B
// still untomled, libgcc.a/libsupc++.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's bound VAs except via the weak emissions above. Do not
// hand-edit toml.
namespace AlibabaCloud {
namespace OSS {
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
        // Canonical per lib_batch9_oss_jsoncpp.cpp CZString (8B:
        // cstr_ +0x00, policy_:2/length_:30 word +0x04 aliased by
        // index_ for array-index keys). Former opaque storage_
        // misstated the type; same 4B slot, decl-only here (this
        // TU never accesses storage_/index_), so codegen is
        // unchanged (verified by rebrew test).
        enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
        const char *cstr_;
        union {
            unsigned int index_;
            struct {
                unsigned int policy_ : 2;
                unsigned int length_ : 30;
            } storage_;
        };
        bool operator<(const CZString &other) const;
    };

    typedef std::map<CZString, Value> ObjectValues;

    // Canonical per lib_batch9_oss_jsoncpp.cpp Value::CommentInfo
    // (.symtab: CommentInfo() @0x0033a165, ~CommentInfo()
    // @0x0033a181 releaseStringValue, setComment @0x0033a1a9;
    // this TU defines only the dtor below, decl-only additions
    // change no codegen here).
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
        void setComment(const char *text, unsigned int length);
    };

    // Canonical member layout/order per lib_batch9_oss_jsoncpp.cpp
    // Value (value_/bits_/comments_ first, methods, then NOTHING
    // else in this TU): the former declaration put the three
    // members before the method declarations, which is legal but
    // non-canonical; worse, start_/limit_ were omitted, giving
    // sizeof(Value)==0x10 here vs 0x18 in every sibling TU
    // (lib_batch9/jsoncpp.cpp: ptrdiff start_@+0x10, limit_@+0x14)
    // and misstating every Value copy/stack slot size in this TU.
    // Bodies below (Value(Value&&), removeMember) touch only
    // value_.string_/bits_/comments_ via initBasic/swap, never
    // start_/limit_, so adding them at +0x10/+0x14 changes no
    // anchored codegen in this TU (verified by rebrew test); the
    // move ctor's hidden `this` copy is by pointer, not by value.
    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    };

    Value(Value &&other);
    void initBasic(ValueType type, bool allocated = false);
    void swap(Value &other);
    void removeMember(const char *key);
    void removeMember(const std::string &key);

    ValueHolder value_;
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10 (canonical; was omitted, 0x10 size)
    ptrdiff_t limit_;       // +0x14 (sizeof(Value)==0x18)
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
    // Canonical layout per jsoncpp.cpp Reader / lib_batch8_jsoncpp.cpp (OSS ctor guards
    // string at +0x50, zero-inits +0x54..+0x64, string-C1 at +0x68,
    // features word at +0x6c; getNextChar @0x3360c0 loads
    // [this+0x58]/[this+0x5c]). libstdc++ sizes (Linaro 4.9.4,
    // ARM32): stack/deque 0x28 each, string 0x04 (COW), so
    // begin_ lands at +0x54. nodes_ stays at +0x00, so
    // currentValue()/addErrorAndRecover() codegen is unchanged.
    std::stack<Value *> nodes_;          // +0x00 (0x28)
    std::deque<ErrorInfo> errors_;       // +0x28 (0x28)
    std::string document_;               // +0x50 (0x04)
    const char *begin_;                  // +0x54
    const char *end_;                    // +0x58
    const char *current_;                // +0x5c
    const char *lastValueBegin_;         // +0x60 (verified in jsoncpp.cpp)
    Value *lastValue_;                   // +0x64
    std::string comment_;                // +0x68 (0x04)
    // Typed per jsoncpp.cpp Features (4 bools, 4B); was opaque
    // uint32_t word. No body in this TU touches features_, so
    // codegen unchanged; collectComments_ stays +0x70.
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    Features features_;                  // +0x6c (4B)
    bool collectComments_;               // +0x70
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
    // Same canonical layout as Reader above / lib_batch8_jsoncpp.cpp
    // (OurReader ctor @0x336688: stack C1 at +0x00, errors deque C1
    // at +0x28, string C1 at +0x50, zero-inits +0x54/+0x58/+0x60/
    // +0x64, string C1 at +0x68, features word at +0x6c, byte at
    // +0x78; getNextChar @0x338954 loads [this+0x58]/[this+0x5c]).
    // nodes_ unchanged at +0x00.
    std::stack<Value *> nodes_;          // +0x00 (0x28)
    std::deque<ErrorInfo> errors_;       // +0x28 (0x28)
    std::string document_;               // +0x50 (0x04)
    const char *begin_;                  // +0x54
    const char *end_;                    // +0x58
    const char *current_;                // +0x5c
    const char *lastValueBegin_;         // +0x60
    Value *lastValue_;                   // +0x64
    std::string comment_;                // +0x68 (0x04)
    // Typed per jsoncpp.cpp OurFeatures (12 bools, 12B); was
    // uint8_t features_[12]. No body in this TU touches it.
    struct OurFeatures {
        bool allowComments_;
        bool allowTrailingCommas_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
        bool allowSingleQuotes_;
        bool allowSpecialFloats_;
        bool failIfExtra_;
        bool rejectDupKeys_;
        bool allowConstObject_;
        bool allowArrayExpr_;
        bool allowExpression_;
    };
    // 12 bools = 12B slot. jsoncpp.cpp OurFeatures additionally
    // declares stackLimit_/allowEmptyString_ after static all()
    // (14B total there); this TU's ctor evidences collectComments_
    // byte at +0x78, so the 12B slot (+0x6c..0x77) is kept exact.
    OurFeatures features_;               // +0x6c (12B slot per ctor ldmia copy)
    bool collectComments_;               // +0x78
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
    // _ZTVN12AlibabaCloud3OSS4Json6WriterE @0x69de68 (20B,
    // .data.rel.ro): pure dtor + pure write at word 4; StyledWriter
    // overrides it (lib_batch7_jsoncpp.cpp twin, same spelling).
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class StyledWriter : public Writer {
public:
    // _ZTVN12AlibabaCloud3OSS4Json12StyledWriterE @0x69de38 (20B):
    // word4 == StyledWriter::write @0x33eec8 (.symtab).
    std::string write(const Value &value);
    void writeIndent();
    void writeWithIndent(const std::string &value);
private:
    // C1 @0x33ee64 (rebrew binary asm): WriterC1 bl @0x34216c,
    // vptr store [this], vector C1 at this+4, string C1 at
    // this+0x10 (document_), string C1 at this+0x14
    // (indentString_), 74@[this+0x18] (rightMargin_), 3@[this+0x1c]
    // (indentSize_), byte 0@[this+0x20] (addChildValues_). So the
    // former flat childValues_@+0x00/rightMargin_@+0x0c dropped the
    // Writer vptr word; document_@+0x10 coincidentally survived.
    // writeWithIndent @0x33f6e8 only touches document_@+0x10, so
    // this TU's anchored codegen is unchanged.
    struct Offsets { uint32_t begin_; uint32_t end_; uint32_t capacity_; };
    Offsets childValues_;  // +0x04 (12B vector payload)
    std::string document_;    // +0x10
    std::string indentString_; // +0x14
    uint32_t rightMargin_; // +0x18 (74 in C1)
    uint32_t indentSize_;  // +0x1c (3 in C1)
    uint32_t addChildValues_; // +0x20 (0 byte in C1; upstream bool)
};

class StyledStreamWriter {
public:
    void writeIndent();
    void indent();
private:
    // Canonical per lib_batch8_jsoncpp.cpp StyledStreamWriter:
    // writeIndent @0x340264 loads ostream* at this+0x0c and
    // streams indentString_ at this+0x10; indent() appends
    // indentation_ (+0x18) to indentString_. rightMargin_ word
    // at +0x14 per twin layout (untouched here). Tail bits_ word
    // at +0x1c (addChildValues_:1 + indented_:1, twin
    // lib_batch8_jsoncpp.cpp) was omitted, truncating sizeof to
    // 0x1c vs 0x20; decl-only here (no body touches +0x1c).
    struct ChildValues { uint32_t begin_; uint32_t end_; uint32_t capacity_; };
    ChildValues childValues_; // +0x00 (vector<JSONCPP_STRING>, 12B)
    std::ostream *document_; // +0x0c
    std::string indentString_; // +0x10
    uint32_t rightMargin_;   // +0x14
    std::string indentation_; // +0x18
    // Typed bitfield word (was opaque uint32_t bits_): allocation
    // unit still 4B at +0x1c; no body here touches it.
    struct {
        unsigned int addChildValues_ : 1; // +0x1c bit0
        unsigned int indented_ : 1;       // +0x1c bit1
    } bits_;
};

// True StreamWriter-derived layout (lib_batch8_jsoncpp.cpp twin):
// _ZTIN12AlibabaCloud3OSS4Json23BuiltStyledStreamWriterE @0x69dedc
// OBJECT 12 .data.rel.ro = {vptr 0x6a1508, name _ZTS...@0x623234,
// base _ZTIN...12StreamWriterE @0x69df14}; _ZTV...BuiltStyled...
// @0x69de20 OBJECT 20 = [0, ZTI, D1 @0x349e68, D0 @0x349ee0,
// write @0x340640] (.symtab). The former flat void* vptr_ stub
// emitted no _ZTV/_ZTI and misstated the base; declaring the
// StreamWriter base (declared immediately below, sout_ @+0x04)
// restores vptr@+0/sout@+4 with identical member offsets, so
// indent() codegen is unchanged.
class StreamWriter {
public:
    class Factory {
    public:
        Factory();
        virtual ~Factory();
        // _ZTVN12AlibabaCloud3OSS4Json12StreamWriter7FactoryE
        // @0x69deb0 OBJECT 20 .data.rel.ro: [offset0, TI, 0, 0,
        // __cxa_pure_virtual] (weak-ish D1/D0 @0x3412c0/0x3412f4 in
        // lib_batch9, slots null here as above); StreamWriterBuilder
        // ZTV @0x69de80 OBJECT 20 slot2 == newStreamWriter.
        virtual StreamWriter *newStreamWriter() const = 0;
    };
    StreamWriter();
    virtual ~StreamWriter();
    virtual void write(const Value &value, std::ostream *out) = 0;

private:
    std::ostream *sout_; // +0x04 (StreamWriterC1 @0x34123c stores vptr, 0)
};

class BuiltStyledStreamWriter : public StreamWriter {
public:
    // ZTV slot 2 == write(const Value &, std::ostream *) @0x340640
    // (see header comment); declaration-only here (body in the
    // lib_batch9 twin TU), mirroring lib_batch8_jsoncpp.cpp.
    void write(const Value &value, std::ostream *out);
    void indent();

private:
    struct ChildValues { uint32_t begin_; uint32_t end_; uint32_t capacity_; };
    // indent() @0x340f64: string+= at this+0x14 from string at
    // this+0x1c, confirming indentString_@+0x14 / indentation_@+0x1c.
    // Tail (write() @0x340640 verified via rebrew asm show
    // 0x340640: str [this+4]=sout_, ldrb/bfc/orr on +0x30 bits_
    // addChildValues_ bit0/indented_ bit1, indentString_ at +0x14;
    // indent() @0x340f64: string+= this+0x14 from this+0x1c).
    // C1-family twin lib_batch8_jsoncpp.cpp: str +0x34 =
    // precisionType_, +0x38 = precision_.
    ChildValues childValues_;  // +0x08 (vector<JSONCPP_STRING>, 12B)
    std::string indentString_; // +0x14
    uint32_t rightMargin_;   // +0x18
    std::string indentation_; // +0x1c
    // Upstream jsoncpp CommentStyle (typedef enum None/All/Document);
    // was opaque uint32_t cs_. Enum is 4B, +0x20 unchanged; decl-only
    // here (no body in this TU touches +0x20).
    class CommentStyle {
    public:
        typedef enum { None, All, Document } Enum;
    };
    CommentStyle::Enum cs_;     // +0x20
    std::string colonSymbol_;     // +0x24
    std::string nullSymbol_;      // +0x28
    std::string endingLineFeedSymbol_; // +0x2c
    // Typed bitfield word (was opaque uint32_t bits_): write()
    // @0x340640 ldrb/bfc/orr evidences bits 0/1 (addChildValues_/
    // indented_); useSpecialFloats_ bit2 per upstream/twin
    // lib_batch8_jsoncpp.cpp. Allocation unit still 4B at +0x30.
    struct {
        unsigned int addChildValues_ : 1;    // +0x30 bit0
        unsigned int indented_ : 1;          // +0x30 bit1
        unsigned int useSpecialFloats_ : 1;  // +0x30 bit2
    } bits_;
    uint32_t precisionType_;     // +0x34
    uint32_t precision_;         // +0x38
};

class CharReader {
public:
    class Factory {
    public:
        Factory();
        virtual ~Factory();
        // _ZTVN12AlibabaCloud3OSS4Json10CharReader7FactoryE @0x69df68
        // OBJECT 20 .data.rel.ro (symtab): [offset0, TI, 0, 0,
        // 0x3414dc] — D1/D0 slots null (weak D1/D2 @0x341d64/D0
        // @0x341d98 exist as symbols but vtable slots are 0, as in
        // lib_batch9 twin; relocations zeroed in file image), slot2
        // __cxa_pure_virtual PLT. CharReaderBuilder ZTV @0x69dec8
        // OBJECT 20: [0, TI, D1 @0x338ec4, D0 @0x338f0c, newCharReader].
        // This TU owns only CR Factory D0 @0x341d98 (rebrew-functions.toml);
        // C1 @0x3420a4 + SW Factory D1/D0/C1 owned by lib_batch9.
        virtual CharReader *newCharReader() const = 0;
    };
};

class StreamWriterBuilder : public StreamWriter::Factory {
public:
    virtual ~StreamWriterBuilder();
    // virtual: overrides StreamWriter::Factory::newStreamWriter()
    // pure virtual (slot 2 in _ZTV...StreamWriterBuilderE @0x69de80
    // OBJECT 20); explicit virtual keeps vtable-slot intent typed.
    virtual StreamWriter *newStreamWriter() const;
};

static void releaseStringValue(char *value, unsigned int length);
static std::string valueToQuotedStringN(const char *value, unsigned int length);
std::string valueToString(LargestInt value);
std::string valueToString(LargestUInt value);
static char getDecimalPoint();
static bool IsIntegral(double d);
std::string valueToString(int value);
std::string valueToString(unsigned int value);
std::string valueToQuotedString(const char *value);

// --- Reader (0x00336078..0x003360a4) ---
// ADDRESS: FIRMWAREEXE 0x00336078
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader18addErrorAndRecoverERKSsRNS2_5TokenENS2_9TokenTypeE
bool AlibabaCloud::OSS::Json::Reader::addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x003360a4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader12currentValueEv
Value &AlibabaCloud::OSS::Json::Reader::currentValue()
{
    return *(nodes_.top());
}

// --- OurReader (0x0033890c..0x00338938) ---
// ADDRESS: FIRMWAREEXE 0x0033890c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader18addErrorAndRecoverERKSsRNS2_5TokenENS2_9TokenTypeE
bool AlibabaCloud::OSS::Json::OurReader::addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x00338938
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader12currentValueEv
Value &AlibabaCloud::OSS::Json::OurReader::currentValue()
{
    return *(nodes_.top());
}

// --- ValueIteratorBase / ValueConstIterator / ValueIterator (0x003399e0..0x00339e70) ---
// ADDRESS: FIRMWAREEXE 0x003399e0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json17ValueIteratorBaseC2Ev
AlibabaCloud::OSS::Json::ValueIteratorBase::ValueIteratorBase()
    : current_(), isNull_(true)
{
}

// ADDRESS: FIRMWAREEXE 0x00339a00
// SYMBOL: _ZN12AlibabaCloud3OSS4Json17ValueIteratorBaseC2ERKSt17_Rb_tree_iteratorISt4pairIKNS1_5Value8CZStringES5_EE
AlibabaCloud::OSS::Json::ValueIteratorBase::ValueIteratorBase(const ObjectIterator &current)
    : current_(current), isNull_(false)
{
}

// ADDRESS: FIRMWAREEXE 0x00339a24
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json17ValueIteratorBase5derefEv
Value &AlibabaCloud::OSS::Json::ValueIteratorBase::deref() const
{
    return current_->second;
}

// ADDRESS: FIRMWAREEXE 0x00339a40
// SYMBOL: _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase9incrementEv
void AlibabaCloud::OSS::Json::ValueIteratorBase::increment()
{
    ++current_;
}

// ADDRESS: FIRMWAREEXE 0x00339a58
// SYMBOL: _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase9decrementEv
void AlibabaCloud::OSS::Json::ValueIteratorBase::decrement()
{
    --current_;
}

// ADDRESS: FIRMWAREEXE 0x00339af8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase4copyERKS2_
void AlibabaCloud::OSS::Json::ValueIteratorBase::copy(const ValueIteratorBase &other)
{
    current_ = other.current_;
    isNull_ = other.isNull_;
}

// ADDRESS: FIRMWAREEXE 0x00339d3c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18ValueConstIteratorC2ERKSt17_Rb_tree_iteratorISt4pairIKNS1_5Value8CZStringES5_EE
AlibabaCloud::OSS::Json::ValueConstIterator::ValueConstIterator(const ObjectIterator &current)
    : ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x00339d90
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18ValueConstIteratoraSERKNS1_17ValueIteratorBaseE
ValueConstIterator &AlibabaCloud::OSS::Json::ValueConstIterator::operator=(const ValueIteratorBase &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00339dcc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13ValueIteratorC2ERKSt17_Rb_tree_iteratorISt4pairIKNS1_5Value8CZStringES5_EE
AlibabaCloud::OSS::Json::ValueIterator::ValueIterator(const ObjectIterator &current)
    : ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x00339e70
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13ValueIteratoraSERKS2_
ValueIterator &AlibabaCloud::OSS::Json::ValueIterator::operator=(const ValueIterator &other)
{
    copy(other);
    return *this;
}

// --- Value (0x0033a180..0x0033cecc) ---
// ADDRESS: FIRMWAREEXE 0x0033a180
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value11CommentInfoD2Ev
AlibabaCloud::OSS::Json::Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        releaseStringValue(comment_, 0);
}

// ADDRESS: FIRMWAREEXE 0x0033aa90
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC2EOS2_
AlibabaCloud::OSS::Json::Value::Value(Value &&other)
{
    initBasic(nullValue);
    swap(other);
}

// ADDRESS: FIRMWAREEXE 0x0033cecc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value12removeMemberERKSs
void AlibabaCloud::OSS::Json::Value::removeMember(const std::string &key)
{
    removeMember(key.c_str());
}

// --- PathArgument (0x0033da38..0x0033da60) ---
// ADDRESS: FIRMWAREEXE 0x0033da38
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12PathArgumentC2Ev
AlibabaCloud::OSS::Json::PathArgument::PathArgument()
    : key_(), index_(), kind_(kindNone)
{
}

// ADDRESS: FIRMWAREEXE 0x0033da60
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12PathArgumentC2Ej
AlibabaCloud::OSS::Json::PathArgument::PathArgument(unsigned int index)
    : key_(), index_(index), kind_(kindIndex)
{
}

// --- StyledWriter / StyledStreamWriter / BuiltStyledStreamWriter (0x0033f6e8..0x00340f64) ---
// ADDRESS: FIRMWAREEXE 0x0033f6e8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StyledWriter15writeWithIndentERKSs
void AlibabaCloud::OSS::Json::StyledWriter::writeWithIndent(const std::string &value)
{
    writeIndent();
    document_ += value;
}

// ADDRESS: FIRMWAREEXE 0x00340264
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18StyledStreamWriter11writeIndentEv
void AlibabaCloud::OSS::Json::StyledStreamWriter::writeIndent()
{
    *document_ << '\n' << indentString_;
}

// ADDRESS: FIRMWAREEXE 0x003402cc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18StyledStreamWriter6indentEv
void AlibabaCloud::OSS::Json::StyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x00340f64
// SYMBOL: _ZN12AlibabaCloud3OSS4Json23BuiltStyledStreamWriter6indentEv
void AlibabaCloud::OSS::Json::BuiltStyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// --- StreamWriterBuilder (0x003413a4) ---
// ADDRESS: FIRMWAREEXE 0x003413a4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json19StreamWriterBuilderD0Ev
AlibabaCloud::OSS::Json::StreamWriterBuilder::~StreamWriterBuilder() {}

// --- InRange instantiations (0x00341b50..0x00341c64) ---
// Internal-linkage template owned by this TU (instantiations between
// StreamWriterBuilder and CharReader::Factory in VA order); declared
// static here so the four explicit instantiations below bind to the
// name-bound toml rows (no ADDRESS: anchors on the template def).
template <typename T, typename U>
static bool InRange(double d, T min, U max)
{
    return d >= min && d <= max;
}

// 0x00341b50 / 0x00341b94 / 0x00341bd8 / 0x00341c20
// (even VAs; .symtab nm odd Thumb adds 1: 0x341b51/0x341b95/
// 0x341bd9/0x341c21, sizes 0x44/0x44/0x48/0x44, last ends 0x341c64)
template bool InRange<int, int>(double, int, int);
template bool InRange<int, unsigned int>(double, int, unsigned int);
template bool InRange<long long, long long>(double, long long, long long);
template bool InRange<int, unsigned long long>(double, int, unsigned long long);

// --- CharReader::Factory (0x00341d98) ---
// ADDRESS: FIRMWAREEXE 0x00341d98
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10CharReader7FactoryD0Ev
AlibabaCloud::OSS::Json::CharReader::Factory::~Factory() {}

// --- Reader::ErrorInfo / Reader::StructuredError (0x00341eb8..0x00341f0c) ---
// ADDRESS: FIRMWAREEXE 0x00341eb8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader9ErrorInfoC2Ev
AlibabaCloud::OSS::Json::Reader::ErrorInfo::ErrorInfo() {}

// ADDRESS: FIRMWAREEXE 0x00341ed4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader9ErrorInfoD2Ev
AlibabaCloud::OSS::Json::Reader::ErrorInfo::~ErrorInfo() {}

// ADDRESS: FIRMWAREEXE 0x00341ef0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader15StructuredErrorC2Ev
AlibabaCloud::OSS::Json::Reader::StructuredError::StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x00341f0c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6Reader15StructuredErrorD2Ev
AlibabaCloud::OSS::Json::Reader::StructuredError::~StructuredError() {}

// --- OurReader::ErrorInfo / OurReader::StructuredError (0x00341f28..0x00341f7c) ---
// ADDRESS: FIRMWAREEXE 0x00341f28
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader9ErrorInfoC2Ev
AlibabaCloud::OSS::Json::OurReader::ErrorInfo::ErrorInfo() {}

// ADDRESS: FIRMWAREEXE 0x00341f44
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader9ErrorInfoD2Ev
AlibabaCloud::OSS::Json::OurReader::ErrorInfo::~ErrorInfo() {}

// ADDRESS: FIRMWAREEXE 0x00341f60
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader15StructuredErrorC2Ev
AlibabaCloud::OSS::Json::OurReader::StructuredError::StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x00341f7c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json9OurReader15StructuredErrorD2Ev
AlibabaCloud::OSS::Json::OurReader::StructuredError::~StructuredError() {}

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud

// --- Free functions at EOF, own section (0x00333d38..0x0033ea10;
// qualified defs must stay outside namespace, see header; VA order
// inside the section is getDecimalPoint, IsIntegral, valueToString
// x2, valueToQuotedString) ---
// ADDRESS: FIRMWAREEXE 0x00333d38
// SYMBOL: _ZN12AlibabaCloud3OSS4JsonL15getDecimalPointEv
static __attribute__((used)) char AlibabaCloud::OSS::Json::getDecimalPoint()
{
    struct lconv *lc = localeconv();
    return lc ? *(lc->decimal_point) : '\0';
}

// ADDRESS: FIRMWAREEXE 0x0033d248
// SYMBOL: _ZN12AlibabaCloud3OSS4JsonL10IsIntegralEd
static __attribute__((used)) bool AlibabaCloud::OSS::Json::IsIntegral(double d)
{
    double integral_part;
    return modf(d, &integral_part) == 0.0;
}

// ADDRESS: FIRMWAREEXE 0x0033e218
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13valueToStringEi
std::string AlibabaCloud::OSS::Json::valueToString(int value)
{
    return valueToString(AlibabaCloud::OSS::Json::LargestInt(value));
}

// ADDRESS: FIRMWAREEXE 0x0033e23c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13valueToStringEj
std::string AlibabaCloud::OSS::Json::valueToString(unsigned int value)
{
    return valueToString(AlibabaCloud::OSS::Json::LargestUInt(value));
}

// ADDRESS: FIRMWAREEXE 0x0033ea10
// SYMBOL: _ZN12AlibabaCloud3OSS4Json19valueToQuotedStringEPKc
std::string AlibabaCloud::OSS::Json::valueToQuotedString(const char *value)
{
    return AlibabaCloud::OSS::Json::valueToQuotedStringN(value, strlen(value));
}
