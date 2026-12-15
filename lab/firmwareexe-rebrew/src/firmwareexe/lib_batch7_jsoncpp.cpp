#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <deque>
#include <map>
#include <ostream>
#include <stack>
#include <stdexcept>
#include <string>
#include <string.h>
#include <utility> // std::move (C++11 path below; declared under gnu++98 too; header note below)

// TU layout: two original jsoncpp TUs consolidated here, both
// -O0 -std=gnu++11 -fno-exceptions (all 46 file-bound rows in
// rebrew-functions.toml pin this flag set; do not merge with -O2 Qt
// or -O3 paho TUs, nor with jsoncpp.cpp whose rows pin -O0
// -std=gnu++11 without -fno-exceptions -- VAs interleave, see
// jsoncpp.cpp header). LIBRARY audit 2026-12-14 (rebrew 6.154.0):
// all 46 file-bound rows are kind=LIBRARY note="jsoncpp
// (aliyun-oss-cpp-sdk)" (41 RELOC/5 EXACT, 1266B); the 4 extra
// good() anchors below are the only unbound LIBRARY bodies here --
// Json pair @0x002b8f50/@0x002bbbac (28B each, bare RELOC verdict
// rows: no kind/note/symbol/file, so `rebrew status` LIBRARY
// count excludes them) and OSS pair @0x003365dc/@0x00338e54
// (38B each, already LIBRARY match-lib rows, -fPIC cflags, no
// file= bind). Correction 2026-12-15 (lane-13): 56 ADDRESS
// anchors total in this file (added Json helpers), not 50; the
// 46-row bound count above is unchanged. Duplicate-VA audit
// (cpp_elf_import.py consolidate): Value::swapPayload
// @0x002ae708 anchors here and in lib_batch9_jsoncpp.cpp
// (same -O0 -fno-exceptions body); the toml row @0x002ae708
// carries this TU's -fno-exceptions cflags with no file= bind,
// jsoncpp.cpp's copy is anchorless (SYMBOL-only) -- this TU is
// the canonical anchor; deleting the lib_batch9 anchor is
// that file's lane, not done here. No other VA anchors twice
// in this file. Upstream re-probe requires the third_party/
// aliyun-oss-cpp-sdk submodule initialized (make setup-submodules):
//   Json json_value.cpp/json_reader.cpp/json_writer.cpp FILE
//   blocks (0x002ad71c..0x002c7050) and AlibabaCloud::OSS::Json
//   jsoncpp.cpp FILE block (0x002fe338..0x00349f48, OSS SDK's
//   vendored jsoncpp copy; single FILE symbol in .symtab).
// VA ranges are disjoint, so they stay as two clearly separated
// namespace sections in one file. Section 1 member definitions
// are in stock VA order; class declarations precede them and
// release* helpers (qualified out-of-line definitions) stay at
// section top where they are valid. Section 2 groups its
// release* helpers first (VA 0x0033a0b8/0x0033a0cc, mirroring
// Section 1), then member definitions in VA order from
// 0x002fe338. 56 ADDRESS annotations total (was 50):
// 46 file-bound rows plus 4 anchored good() bodies whose stock
// rows carry no file= bind -- Json Reader::good (0x002b8f50) /
// OurReader::good (0x002bbbac, 28B each, bare RELOC verdict rows
// at the TU flag set) and OSS Reader::good (0x003365dc) /
// OurReader::good (0x00338e54, 38B each, LIBRARY match-lib rows
// with -fPIC cflags) -- so `rebrew verify` scopes this TU to the
// 46 bound rows while `rebrew test` still checks all 56
// annotations. Binding the Json pair needs a correct
// mangled-symbol row (_ZNK4Json6Reader4goodEv /
// _ZNK4Json9OurReader4goodEv) in rebrew-functions.toml;
// `rebrew source register` derives bogus _Json::Reader::good
// symbols from the qualified names and breaks verify with
// EXTRACT_ERROR, so do not run it on this file.
// Re-verified 2026-12-15 (rebrew 6.154.0): `source register
// --dry-run` refuses on the OSS pair ("names
// '_ZNK12AlibabaCloud...Reader4goodEv'; use source rename"),
// `source rehome` finds no function row at the bare Json VAs
// and "does not define" the OSS good() symbols, `library
// bind-source` requires a C .c source, and `source binding
// rebind --dry-run` cannot select a unique definition /
// rejects the path as outside discovery roots -- the Json
// pair stays bare verdict rows and the OSS pair stays
// file-unbound LIBRARY rows until a toml-owner C++ LIBRARY
// binding path exists; rebrew test passes all 56 (46 bound
// rows: 41 RELOC/5 EXACT LIBRARY, 1266B).
// Consolidation re-verified 2026-12-15 (lane-13): Section 1
// member definitions sorted to strict stock VA order
// (0x002ad6d4..0x002c7050; decodePrefixedString, Exception
// dtor/what, and Value move-assign were out of order) --
// in-file reorder only, per-function bytes/sizes unchanged
// (Linaro 4.9.4 -O0 nm check: 119 symbols, identical sizes).
// cpp_elf_import.py consolidate plans for json_value.cpp /
// json_reader.cpp / json_writer.cpp / jsoncpp.cpp (OSS) stay
// unexecuted: splitting Section 1 per stock FILE or merging
// with jsoncpp.cpp (-O0, no -fno-exceptions) needs per-VA
// `rebrew source rehome` (toml, out of scope) + rebind.
// Value::operator= is genuine C++11 move-assignment (`Value&&`)
// under -std=gnu++11 toml rows; under default gnu++98 flags it
// spells by-value (REBREW_JSON_VALUE_MOVE_PARAM, identical
// mangling) so `rebrew test` compiles this TU standalone.
// decodePrefixedString moved to strict VA order at TU top
// (0x002ad6d4 before release* 0x002ad71c/0x002ad730) 2026-12-15
// lane-13; SKIP/no-size rows unchanged (no toml row).
// Consolidation verdict (2026-12-14): two original TUs, one file is
// final -- Json (0x002ad71c..0x002c7050) and OSS Json
// (0x002fe338..0x00349f48) are VA-disjoint, same -O0 -std=gnu++11
// -fno-exceptions flags, already grouped as Section 1/2 below with
// release* helpers at each section top (stock FILE-relative order
// within each section, not global VA order across the two TUs).
// Do not split without a rebind; do not merge with jsoncpp.cpp
// (-O0 without -fno-exceptions, interleaving VAs) or -O2/-O3 TUs.
// STT_FILE audit 2026-12-14: Section 1 anchors map to stock
// json_value.cpp/json_reader.cpp/json_writer.cpp (tu-coverage.txt
// 128/499, 108/585, 26/115 -- upstream jsoncpp split TUs, VA
// 0x002ad71c..0x002c7050) and Section 2 to the OSS vendored
// jsoncpp.cpp FILE block (1003/1050, 0x002fe338..0x00349f48);
// Section 1's three stock TUs share identical -O0 -std=gnu++11
// -fno-exceptions flags, so this file is their already-consolidated
// class-owned TU (Json::Value/Reader/Writer etc., VA-ordered per
// section below). Splitting Section 1 per stock file would need a
// rehome/rebind per row plus -fno-exceptions unification with the
// interleaving jsoncpp.cpp (-O0, no -fno-exceptions) -- not done.

// =====================================================================
// Section 1: Json (upstream jsoncpp json_value/json_reader/
// json_writer TUs, -O0 -std=gnu++11 -fno-exceptions)
// =====================================================================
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

static __attribute__((used)) void releasePrefixedStringValue(char *value);
static __attribute__((used)) void releaseStringValue(char *value, unsigned int length);
static void decodePrefixedString(bool isPrefixed, const char *buffer,
                                 unsigned int *length, const char **value);

} // namespace Json

// ADDRESS: FIRMWAREEXE 0x002ad6d4
// SYMBOL: _ZN4JsonL20decodePrefixedStringEbPKcPjPS1_
static void Json::decodePrefixedString(bool isPrefixed, const char *buffer,
                                 unsigned int *length, const char **value)
{
    if (!isPrefixed) {
        *length = strlen(buffer);
        *value = buffer;
    } else {
        *length = *reinterpret_cast<const unsigned int *>(buffer);
        *value = buffer + 4;
    }
}

// ADDRESS: FIRMWAREEXE 0x002ad71c
// SYMBOL: _ZN4JsonL26releasePrefixedStringValueEPc
static __attribute__((used)) void Json::releasePrefixedStringValue(char *value)
{
    free(value);
}

// ADDRESS: FIRMWAREEXE 0x002ad730
// SYMBOL: _ZN4JsonL18releaseStringValueEPcj
static __attribute__((used)) void Json::releaseStringValue(char *value, unsigned int)
{
    free(value);
}

namespace Json {

// Canonical jsoncpp: Exception derives std::exception (jsoncpp.cpp:
//205, _ZTISt9exception base; _ZTVN4Json9ExceptionE/_ZTVN4Json12RuntimeErrorE/
//10LogicErrorE 20B slots D1/D0+what). Prior root class emitted a 16B
// typeinfo chain with no std::exception base and msg_ at +0x08 (4B
// object on ARM32) vs stock msg_ after the 8B exception subobject;
// definitions below only touch msg_ via what(), so bound D0/what
// bodies stay byte-identical once the base is declared.
class Exception : public std::exception {
public:
    Exception(std::string msg);
    virtual ~Exception() throw();
    virtual const char *what() const throw();
protected:
    std::string msg_;
};

class RuntimeError : public Exception {
public:
    RuntimeError(const std::string &msg);
    virtual ~RuntimeError() throw();
};

class LogicError : public Exception {
public:
    LogicError(const std::string &msg);
    virtual ~LogicError() throw();
};

// Default-flag (gnu++98) spell: by-value mangles identically to
// move-assign for the bound _ZN4Json5ValueaSEOS0_ row; genuine
// Value&& (RRefParam) under -std=gnu++11 toml rows.
#if __cplusplus >= 201103L
#define REBREW_JSON_VALUE_MOVE_PARAM &&
#define REBREW_JSON_MOVE(x) std::move(x)
#else
#define REBREW_JSON_VALUE_MOVE_PARAM
#define REBREW_JSON_MOVE(x) x
#endif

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
    // Canonical Json::Value layout (jsoncpp.cpp / lib_batch8_jsoncpp.cpp):
    // ValueHolder union +0x00 (8B on ARM32), bits_ +0x08, comments_ +0x0c,
    // start_ +0x10, limit_ +0x14; sizeof 0x18. Evidence: initBasic
    // 0x2b04a8 stores [this+#0xc/#0x10/#0x14], Value::swap 0x2ae758 swaps
    // +0xc/+0x10/+0x14. This TU previously had no data members (sizeof 1):
    // bound bodies (swap via other.swap, type()/is* via callees) never
    // touch members directly, so adding the canonical layout is
    // codegen-neutral for bound rows.
    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;
    Value &operator=(Value REBREW_JSON_VALUE_MOVE_PARAM other);
    void swapPayload(Value &other);
    void swap(Value &other);
    bool operator<(const Value &other) const;
    bool operator>(const Value &other) const;
    Int64 asInt64() const;
    UInt64 asUInt64() const;
    LargestInt asLargestInt() const;
    LargestUInt asLargestUInt() const;
    ValueType type() const;
    bool isNull() const;
    bool isBool() const;
    bool isDouble() const;
    bool isNumeric() const;
    bool isString() const;
    bool isArray() const;
    bool isObject() const;
};

class ValueIteratorBase {
public:
    ValueIteratorBase();
    // Declared-only here (bodies in lib_batch8_jsoncpp.cpp, same
    // -O0 -fno-exceptions flag set): binary symbols
    // _ZN4Json17ValueIteratorBase9incrementEv @0x2ad7a8,
    // _ZNK4Json17ValueIteratorBase5derefEv @0x2ad78c,
    // _ZN4Json17ValueIteratorBase9decrementEv @0x2ad7c0,
    // _ZN4Json17ValueIteratorBase4copyERKS0_ @0x2ad860. Mirrors the
    // AlibabaCloud::OSS::Json spelling below in this TU.
    typedef Value::ObjectValues::iterator ObjectIterator;
    void increment();
    void decrement();
    void copy(const ValueIteratorBase &other);
    Value &deref() const;
protected:
    // ObjectIterator (_Rb_tree_iterator, one pointer, 4B) at +0x00,
    // isNull_ at +0x04: ValueIteratorBase ctor 0x2ad748 _Rb_tree_iterator
    // C1 at this+0, strb [this,#4]; deref 0x2ad78c pt() then +8 (second).
    // Prior void* current_ was same size but wrong type vs binary
    // _Rb_tree_iterator< pair<CZString,Value> > symbol (lib_batch8 spellings).
    ObjectIterator current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    ValueConstIterator();
};


class ValueIterator : public ValueIteratorBase {
public:
    ValueIterator();
    // Declared-only here (bodies in lib_batch8_jsoncpp.cpp):
    // binary _ZN4Json13ValueIteratorppEv /
    // _ZNK4Json13ValueIteratordeEv, as in the OSS scope below.
    ValueIterator &operator++();
    Value &operator*() const;
};


class PathArgument {
public:
    enum Kind { kindNone = 0, kindIndex, kindKey };
    ~PathArgument();
private:
    // Full layout per binary ctors (0x2b1d1c string-C1 at +0, index str
    // [this,#4], kind str [this,#8]; 0x2b1d44/0x2b1d6c same): key_ +0x00,
    // index_ +0x04, kind_ +0x08 (sizeof 0x0c); prior key_-only stub was 4B.
    // Dtor 0x2b269c touches only key_, so bound bytes are unchanged.
    std::string key_;
    unsigned int index_;
    Kind kind_;
};


class Path {
public:
    // Static here, unlike pinned upstream jsoncpp (non-static
    // Path::invalidPath, json.h) and unlike the OSS-scope Path
    // below: stock Json invalidPath @0x2b214c is 18B (symtab)
    // framing 2 args (path& + int, str [r7,#4/#0], sub sp,#12);
    // its only caller, Path::makePath @0x2b1fcc, sets r1=location,
    // r0=path with no `this`. Mangling
    // _ZN4Json4Path11invalidPathERKSsi is identical either way;
    // the non-static spelling compiles to the 20B OSS shape
    // (size mismatch 20/18B in rebrew test).
    static void invalidPath(const std::string &path, int location);
};


// Json::Features::all (0x002b6550) / strictMode (0x002b6584) are owned
// by jsoncpp.cpp (the -O0 -std=gnu++11 Json TU whose source_hash earns
// those RELOC rows, with Features::Features at 0x002b6524 in VA order).
// The identical copies formerly here were duplicate VA annotations
// across TUs; this -fno-exceptions TU neither needs nor defines them.

class Reader {
public:
    struct Token {
        unsigned int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        // Canonical 20B: token_ +0x00, message_ +0x0c, extra_ +0x10
        // (jsoncpp.cpp/lib_batch8; getFormatted 0x2b8ae4 loads elem+4).
        Token token_;
        std::string message_;
        const char *extra_;
    };
    bool good() const;
    std::string getFormatedErrorMessages() const;
    std::string getFormattedErrorMessages() const;

private:
    // Canonical full layout per jsoncpp.cpp/lib_batch8_jsoncpp.cpp
    // (Reader ctor 0x2b6604: stackDeque C1 move into +0x00, errors_
    // deque C1 at +0x28, string C1 +0x50/+0x68, ptr nulls
    // +0x54..+0x64, features word +0x6c, bool +0x70; libstdc++
    // stack/deque 0x28 each, string 0x04 COW, so begin_ at +0x54).
    // Reader::good 0x2b8f50 loads only this+0x28 (errors_), so the
    // tail beyond errors_ changes no bound bytes; prior 2-member
    // stub (sizeof 0x50) mis-stated the stock 0x74 object.
    std::stack<Value *> nodes_;          // +0x00 (0x28)
    std::deque<ErrorInfo> errors_;       // +0x28 (0x28)
    std::string document_;               // +0x50 (0x04)
    const char *begin_;                  // +0x54
    const char *end_;                    // +0x58
    const char *current_;                // +0x5c
    const char *lastValueBegin_;         // +0x60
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
    struct Token {
        unsigned int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
    bool good() const;

private:
    // Canonical full layout per jsoncpp.cpp/lib_batch8_jsoncpp.cpp
    // (OurReader ctor 0x2b8fd0: same prefix as Reader -- stack
    // +0x00, errors_ deque +0x28, strings +0x50/+0x68, ptr nulls
    // +0x54..+0x64 -- but 12B OurFeatures copy at +0x6c and
    // collectComments bool at +0x78, parse 0x2b908c). OurReader::
    // good 0x2bbbac loads only this+0x28, so tail past errors_
    // changes no bound bytes; prior 2-member stub was sizeof 0x50.
    std::stack<Value *> nodes_;          // +0x00 (0x28)
    std::deque<ErrorInfo> errors_;       // +0x28 (0x28)
    std::string document_;               // +0x50 (0x04)
    const char *begin_;                  // +0x54
    const char *end_;                    // +0x58
    const char *current_;                // +0x5c
    const char *lastValueBegin_;         // +0x60
    Value *lastValue_;                   // +0x64
    std::string comment_;                // +0x68 (0x04)
    // 12B OurFeatures (jsoncpp.cpp canonical 12-bool field list;
    // ctor 0x2b903a ldm/stm copies 12B at +0x6c, collectComments
    // +0x78). Typed per lib_batch8_oss_jsoncpp.cpp OurFeatures;
    // was uint8_t[12]. No body here touches features_.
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
    OurFeatures features_;               // +0x6c (12B)
    bool collectComments_;               // +0x78
};


class CharReader {
public:
    // firmwareExe _ZTVN4Json10CharReaderE @0x616588 (20B .rodata):
    // [0, _ZTIN4Json10CharReaderE @0x6165f0 (8B), 0, 0, __cxa_pure_virtual
    // @0x314dc] -- pure virtual destructor (D1/D0 slots) plus pure
    // parse at word 4. Non-pure ~CharReader() here filled D1/D0 with
    // this TU's empty dtor, wrong slot contents; out-of-line
    // definition below still emits D0. _ZTI* here is 8B (single
    // __class_type_info: vtable ptr + name ptr, no base) vs 12B for
    // derived Exception/RuntimeError/LogicError/FastWriter below.
    virtual ~CharReader() = 0;
    // OurCharReader::parse overrides parse at the same slot.
    virtual bool parse(const char *, const char *, Value *, std::string *) = 0;
};

class OurCharReader : public CharReader {
public:
    virtual ~OurCharReader();
    bool parse(const char *, const char *, Value *, std::string *);
};

class Writer {
public:
    // firmwareExe _ZTVN4Json6WriterE @0x6168f0 (20B .rodata):
    // [0, _ZTIN4Json6WriterE @0x6169c0 (8B), 0,0,__cxa_pure_virtual]
    // -- pure virtual destructor plus pure write at word 4;
    // StyledWriter::write overrides it there.
    virtual ~Writer() = 0;
    virtual std::string write(const Value &) = 0;
};

class StyledWriter : public Writer {
public:
    virtual ~StyledWriter();
    std::string write(const Value &);
};

class StreamWriter {
public:
    // firmwareExe _ZTVN4Json12StreamWriterE (20B @0x616920,
    // _ZTIN4Json12StreamWriterE @0x616a04 8B): 0,0,__cxa_pure_virtual -- pure virtual destructor plus
    // pure write(Value,ostream*) at word 4 (BuiltStyledStreamWriter
    // ZTV word 4 == _ZN4Json23BuiltStyledStreamWriter5writeERKNS_5ValueEPSo).
    // Omitting write here made this class concrete with a 16B
    // vtable and dropped the override slot from derived classes.
    virtual ~StreamWriter() = 0;
    virtual void write(const Value &value, std::ostream *out) = 0;
};

class BuiltStyledStreamWriter : public StreamWriter {
public:
    virtual ~BuiltStyledStreamWriter();
    void write(const Value &value, std::ostream *out);
};

// ---- Json member definitions in stock VA order (jsoncpp.cpp TU, -O0 -std=gnu++11 -fno-exceptions;
// decodePrefixedString + release* helpers above in VA order (qualified out-of-line definitions);
// decodePrefixedString body moved there 2026-12-15 lane-13) ----
// ADDRESS: FIRMWAREEXE 0x002adaa8
// SYMBOL: _ZN4Json18ValueConstIteratorC2Ev
Json::ValueConstIterator::ValueConstIterator()
    : ValueIteratorBase()
{
}

// ADDRESS: FIRMWAREEXE 0x002adb38
// SYMBOL: _ZN4Json13ValueIteratorC2Ev
Json::ValueIterator::ValueIterator()
    : ValueIteratorBase()
{
}

// ADDRESS: FIRMWAREEXE 0x002adc34
// SYMBOL: _ZN4Json9ExceptionC1ESs
Json::Exception::Exception(std::string msg)
    : msg_(REBREW_JSON_MOVE(msg))
{
}

// ADDRESS: FIRMWAREEXE 0x002adcac
// SYMBOL: _ZN4Json9ExceptionD0Ev
Json::Exception::~Exception() throw() {}

// ADDRESS: FIRMWAREEXE 0x002adccc
// SYMBOL: _ZNK4Json9Exception4whatEv
const char *Json::Exception::what() const throw()
{
    return msg_.c_str();
}

// ADDRESS: FIRMWAREEXE 0x002adce8
// SYMBOL: _ZN4Json12RuntimeErrorC1ERKSs
Json::RuntimeError::RuntimeError(const std::string &msg)
    : Exception(msg)
{
}

// ADDRESS: FIRMWAREEXE 0x002add2c
// SYMBOL: _ZN4Json10LogicErrorC1ERKSs
Json::LogicError::LogicError(const std::string &msg)
    : Exception(msg)
{
}

// ADDRESS: FIRMWAREEXE 0x002ae6ec
// SYMBOL: _ZN4Json5ValueaSEOS0_
Value &Json::Value::operator=(Value REBREW_JSON_VALUE_MOVE_PARAM other)
{
    other.swap(*this);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002ae708
// SYMBOL: _ZN4Json5Value11swapPayloadERS0_
void Json::Value::swapPayload(Value &other)
{
    std::swap(bits_, other.bits_);
    std::swap(value_, other.value_);
}

// ADDRESS: FIRMWAREEXE 0x002ae758
// SYMBOL: _ZN4Json5Value4swapERS0_
void Json::Value::swap(Value &other)
{
    swapPayload(other);
    std::swap(comments_, other.comments_);
    std::swap(start_, other.start_);
    std::swap(limit_, other.limit_);
}

// ADDRESS: FIRMWAREEXE 0x002aeacc
// SYMBOL: _ZNK4Json5ValuegtERKS0_
bool Json::Value::operator>(const Value &other) const
{
    return other < *this;
}

// ADDRESS: FIRMWAREEXE 0x002af774
// SYMBOL: _ZNK4Json5Value12asLargestIntEv
LargestInt Json::Value::asLargestInt() const
{
    return asInt64();
}

// ADDRESS: FIRMWAREEXE 0x002af790
// SYMBOL: _ZNK4Json5Value13asLargestUIntEv
LargestUInt Json::Value::asLargestUInt() const
{
    return asUInt64();
}

// ADDRESS: FIRMWAREEXE 0x002b14e8
// SYMBOL: _ZNK4Json5Value6isNullEv
bool Json::Value::isNull() const
{
    return type() == nullValue;
}

// ADDRESS: FIRMWAREEXE 0x002b150c
// SYMBOL: _ZNK4Json5Value6isBoolEv
bool Json::Value::isBool() const
{
    return type() == booleanValue;
}

// ADDRESS: FIRMWAREEXE 0x002b1894
// SYMBOL: _ZNK4Json5Value9isNumericEv
bool Json::Value::isNumeric() const
{
    return isDouble();
}

// ADDRESS: FIRMWAREEXE 0x002b18ac
// SYMBOL: _ZNK4Json5Value8isStringEv
bool Json::Value::isString() const
{
    return type() == stringValue;
}

// ADDRESS: FIRMWAREEXE 0x002b18d0
// SYMBOL: _ZNK4Json5Value7isArrayEv
bool Json::Value::isArray() const
{
    return type() == arrayValue;
}

// ADDRESS: FIRMWAREEXE 0x002b18f4
// SYMBOL: _ZNK4Json5Value8isObjectEv
bool Json::Value::isObject() const
{
    return type() == objectValue;
}

// ADDRESS: FIRMWAREEXE 0x002b214c
// SYMBOL: _ZN4Json4Path11invalidPathERKSsi
void Json::Path::invalidPath(const std::string &, int)
{
}

// ADDRESS: FIRMWAREEXE 0x002b269c
// SYMBOL: _ZN4Json12PathArgumentD1Ev
Json::PathArgument::~PathArgument() {}

// ADDRESS: FIRMWAREEXE 0x002b6310
// SYMBOL: _ZN4Json10LogicErrorD0Ev
Json::LogicError::~LogicError() throw() {}

// ADDRESS: FIRMWAREEXE 0x002b6360
// SYMBOL: _ZN4Json12RuntimeErrorD0Ev
Json::RuntimeError::~RuntimeError() throw() {}

// ADDRESS: FIRMWAREEXE 0x002b8ac8
// SYMBOL: _ZNK4Json6Reader24getFormatedErrorMessagesEv
std::string Json::Reader::getFormatedErrorMessages() const
{
    return getFormattedErrorMessages();
}

// ADDRESS: FIRMWAREEXE 0x002b8f50
// SYMBOL: _ZNK4Json6Reader4goodEv
bool Json::Reader::good() const
{
    return errors_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002bbbac
// SYMBOL: _ZNK4Json9OurReader4goodEv
bool Json::OurReader::good() const
{
    return errors_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002bcb04
// SYMBOL: _ZN4Json10CharReaderD0Ev
Json::CharReader::~CharReader() {}

// ADDRESS: FIRMWAREEXE 0x002c24d4
// SYMBOL: _ZN4Json13OurCharReaderD0Ev
Json::OurCharReader::~OurCharReader() {}

// ADDRESS: FIRMWAREEXE 0x002c3074
// SYMBOL: _ZN4Json6WriterD0Ev
Json::Writer::~Writer() {}

// ADDRESS: FIRMWAREEXE 0x002c5da0
// SYMBOL: _ZN4Json12StreamWriterD0Ev
Json::StreamWriter::~StreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x002c6fe0
// SYMBOL: _ZN4Json23BuiltStyledStreamWriterD0Ev
Json::BuiltStyledStreamWriter::~BuiltStyledStreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x002c7050
// SYMBOL: _ZN4Json12StyledWriterD0Ev
Json::StyledWriter::~StyledWriter() {}

// Layout guards (same canonical Value shape as jsoncpp_extra.cpp
// OSS guards): ValueHolder union 8B + bits_ +0x08, comments_
// +0x0c, start_ +0x10, limit_ +0x14; sizeof 0x18 on ARM32. Guards
// emit no code; guarded to 32-bit so host LP64 syntax checks (8B
// pointers) still parse, and to C++11 (pinned -std=gnu++11 rows).
#if !defined(__LP64__) && !defined(_WIN64) && __cplusplus >= 201103L
static_assert(sizeof(Json::Value::CZString) == 8, "CZString 8B");
static_assert(offsetof(Json::Value, value_) == 0x00, "Value value_ +0x00");
static_assert(offsetof(Json::Value, bits_) == 0x08, "Value bits_ +0x08");
static_assert(offsetof(Json::Value, comments_) == 0x0c, "Value comments_ +0x0c");
static_assert(offsetof(Json::Value, start_) == 0x10, "Value start_ +0x10");
static_assert(offsetof(Json::Value, limit_) == 0x14, "Value limit_ +0x14");
static_assert(sizeof(Json::Value) == 0x18, "Value 0x18");
static_assert(sizeof(Json::PathArgument) == 0x0c, "PathArgument 0x0c");
// Reader/OurReader feature-struct sizes are private nested types;
// their +0x6c/+0x70/+0x78 offsets follow from the canonical
// layout comment above (no offsetof possible without friendship).
#endif

} // namespace Json

// =====================================================================
// Section 2: AlibabaCloud::OSS::Json (OSS SDK vendored jsoncpp.cpp
// TU, same -O0 -std=gnu++11 -fno-exceptions flags; VA range
// 0x002fe338..0x00349f48 disjoint from Section 1)
// =====================================================================
namespace AlibabaCloud {
namespace OSS {
namespace Json {

static __attribute__((used)) void releasePrefixedStringValue(char *value);
static __attribute__((used)) void releaseStringValue(char *value, unsigned int length);

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud

// ADDRESS: FIRMWAREEXE 0x0033a0b8
// SYMBOL: _ZN12AlibabaCloud3OSS4JsonL26releasePrefixedStringValueEPc
static __attribute__((used)) void AlibabaCloud::OSS::Json::releasePrefixedStringValue(char *value)
{
    free(value);
}

// ADDRESS: FIRMWAREEXE 0x0033a0cc
// SYMBOL: _ZN12AlibabaCloud3OSS4JsonL18releaseStringValueEPcj
static __attribute__((used)) void AlibabaCloud::OSS::Json::releaseStringValue(char *value, unsigned int)
{
    free(value);
}

namespace AlibabaCloud { namespace OSS { namespace Json {

typedef int64_t Int64;
typedef uint64_t UInt64;
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;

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
    // Canonical OSS Json::Value layout (matches Json-scope Value
    // above): ValueHolder union +0x00 (8B), bits_ +0x08,
    // comments_ +0x0c, start_ +0x10, limit_ +0x14; sizeof 0x18.
    // Evidence: OSS initBasic 0x33c5fc stores this+0x0c/+0x10/+0x14
    // (`str [r3,#12/#16/#20]`), identical tail to Json initBasic
    // 0x2b04a8. Sibling lib_batch8_oss_jsoncpp.cpp's 0x10 stub
    // (prefix only, custom pad layout there) truncates this tail;
    // bound bodies here (ValueIterator++/Reader::good/FastWriter
    // setters) never touch Value members, so codegen is unchanged.
    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14 (sizeof(Value) == 0x18)
};

class ValueIteratorBase {
public:
    typedef Value::ObjectValues::iterator ObjectIterator;
    ValueIteratorBase();
    // Declared-only (bodies in lib_batch8_jsoncpp.cpp OSS scope):
    // binary _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase4copyERKS2_
    // @0x339af8, _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase9decrementEv
    // @0x339a58, as in the Json scope above.
    void increment();
    void decrement();
    void copy(const ValueIteratorBase &other);
    Value &deref() const;
protected:
    // ObjectIterator at +0x00, isNull_ +0x04: OSS ctor 0x3399e0 _Rb_tree
    // C1 at this+0 (deref 0x339a24 pt()+8); prior void* same size, wrong type.
    ObjectIterator current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    ValueConstIterator();
};


class ValueIterator : public ValueIteratorBase {
public:
    ValueIterator();
    ValueIterator &operator++();
    Value &operator*() const;
};

class PathArgument {
public:
    enum Kind { kindNone = 0, kindIndex, kindKey };
    ~PathArgument();
private:
    // key_ +0x00, index_ +0x04, kind_ +0x08 (OSS ctors 0x33da38/0x33da60/
    // 0x33da88 str [this,#4]/#8); prior key_-only stub was 4B. Dtor
    // 0x341cf4 touches only key_, bound bytes unchanged.
    std::string key_;
    unsigned int index_;
    Kind kind_;
};


class Path {
public:
    // Non-static here, unlike the Json-scope Path above: stock OSS
    // invalidPath @0x33ddfc is 20B (symtab) framing 3 args (this +
    // string& + int, str [r7,#12/#8/#4], sub sp,#20), vs Json-scope
    // 18B static @0x2b214c framing 2 args (sub sp,#12). Mangling
    // _ZN12AlibabaCloud3OSS4Json4Path11invalidPathERKSsi is identical
    // either way; the prior `static` spelling compiled to the 7B
    // Json shape (size mismatch 7/18B in rebrew test).
    void invalidPath(const std::string &path, int location);
};


class Reader {
public:
    struct Token {
        unsigned int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
    std::string getFormatedErrorMessages() const;
    std::string getFormattedErrorMessages() const;
    // Binary _ZNK12AlibabaCloud3OSS4Json6Reader4goodEv @0x3365dc
    // (38B): errors_ deque size()==0 at this+0x28 (cf. Json scope
    // Reader::good @0x2b8f50, 28B empty()). Body below is anchored
    // (file test checks it; toml row stays LIBRARY/no file= bind --
    // library-attribution owns binding).
    bool good() const;
private:
    // Canonical layout (OSS ctor 0x334094: stack move into +0x00,
    // errors deque C1 at +0x28, string C1 +0x50, ptr nulls +0x54..+0x64,
    // string C1 +0x68, Features word +0x6c, bool +0x70; getFormatted
    // 0x336204 this+0x28 deque begin). Prior memberless stub was 1B;
    // bound getFormated (0x3361e8) only forwards, bytes unchanged.
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueBegin_;
    Value *lastValue_;
    std::string comment_;
    // Typed per jsoncpp.cpp Features (4 bools, 4B); was opaque
    // uint32_t word (lib_batch8_oss_jsoncpp.cpp spelling). No body
    // here touches features_; collectComments_ stays +0x70.
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    Features features_;                  // +0x6c (4B)
    bool collectComments_;
};

class OurReader {
public:
    struct Token {
        unsigned int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
    // Binary _ZNK12AlibabaCloud3OSS4Json9OurReader4goodEv
    // @0x338e54 (38B): errors_.size()==0 at this+0x28, same shape
    // as OSS Reader::good above. Body below anchored (LIBRARY
    // row, no file= bind in rebrew-functions.toml).
    bool good() const;
private:
    // Same canonical prefix as Reader (OSS OurReader ctor
    // @0x336688 -- lib_batch8_oss_jsoncpp.cpp): stack +0x00,
    // errors deque +0x28, string +0x50, ptrs +0x54..+0x64,
    // string +0x68, features word +0x6c, byte +0x78.
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueBegin_;
    Value *lastValue_;
    std::string comment_;
    // 12B OurFeatures at +0x6c (OSS ctor 0x3366f2 ldm/stm at +0x6c,
    // collectComments strb +0x78) + bool at +0x78, as in Json scope
    // above. Typed per lib_batch8_oss_jsoncpp.cpp; was uint64_t /
    // uint8_t[12]: same span, wrong type/alignment.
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
    OurFeatures features_;               // +0x6c (12B)
    bool collectComments_; // +0x78
};


class Writer {
public:
    // firmwareExe _ZTVN12AlibabaCloud3OSS4Json6WriterE @0x69de68
    // (20B, .data.rel.ro -- not .rodata: the OSS jsoncpp TU was
    // built -fPIC/relocatable, unlike the Json-scope TU's
    // .rodata vtables): [0, _ZTIN12AlibabaCloud3OSS4Json6WriterE
    // @0x69df00 (8B, .data.rel.ro, __class_type_info), 0, 0,
    // __cxa_pure_virtual @0x314dc] -- pure virtual destructor
    // plus pure write at word 4; FastWriter/StyledWriter
    // override it. No OSS-scope Exception/RuntimeError/LogicError
    // _ZTV/_ZTI symbols exist in .symtab at all (OSS reuses the
    // Json-scope ::Json::Exception types above).
    virtual ~Writer() = 0;
    virtual std::string write(const Value &) = 0;
};

class FastWriter : public Writer {
public:
    // Canonical layout as in jsoncpp.cpp FastWriter (Json scope):
    // document_ +0x04 (vptr +0x00), bools +0x08/+0x09/+0x0a. OSS ctor
    // and enableYAMLCompatibility strb [this,#8] @0x33eae0 confirm.
    // Members public here to match jsoncpp.cpp spelling; bodies
    // below only store the bools, so offsets/codegen unchanged.
    std::string document_;              // +0x04
    bool yamlCompatibilityEnabled_;     // +0x08
    bool dropNullPlaceholders_;         // +0x09
    bool omitEndingLineFeed_;           // +0x0a
    virtual ~FastWriter();
    // _ZTVN12AlibabaCloud3OSS4Json10FastWriterE @0x69de50 (20B,
    // .data.rel.ro): word4 FastWriter::write @0x33eb1c; _ZTI...10FastWriterE
    // @0x69def4 (12B) base word _ZTI...6WriterE @0x69df00.
    // FastWriter::write(const Value&) overrides Writer::write.
    std::string write(const Value &);
    void enableYAMLCompatibility();
    void dropNullPlaceholders();
    void omitEndingLineFeed();
};

class StyledWriter : public Writer {
public:
    virtual ~StyledWriter();
    std::string write(const Value &);
};

class StreamWriter {
public:
    // firmwareExe _ZTVN12AlibabaCloud3OSS4Json12StreamWriterE (20B
    // @0x69de98, .data.rel.ro): [0, _ZTIN12AlibabaCloud3OSS4Json12StreamWriterE
    // @0x69df14 (8B, .data.rel.ro), 0, 0, __cxa_pure_virtual
    // @0x314dc] -- pure virtual destructor plus pure
    // write(Value,ostream*) at word 4 (BuiltStyled ZTV word 4 ==
    // ...5writeERKNS1_5ValueEPSo).
    virtual ~StreamWriter() = 0;
    virtual void write(const Value &value, std::ostream *out) = 0;
};

class BuiltStyledStreamWriter : public StreamWriter {
public:
    virtual ~BuiltStyledStreamWriter();
    void write(const Value &value, std::ostream *out);
};

class CharReader {
public:
    // firmwareExe _ZTVN12AlibabaCloud3OSS4Json10CharReaderE
    // @0x69df50 (20B, .data.rel.ro): [0, _ZTI...10CharReaderE
    // @0x69df8c (8B, .data.rel.ro), 0, 0, __cxa_pure_virtual
    // @0x314dc] -- pure virtual destructor plus pure parse at
    // word 4; OurCharReader::parse overrides it. (Json-scope
    // analog _ZTVN4Json10CharReaderE @0x616588 is .rodata.)
    virtual ~CharReader() = 0;
    virtual bool parse(const char *, const char *, Value *, std::string *) = 0;
};

class OurCharReader : public CharReader {
public:
    virtual ~OurCharReader();
    bool parse(const char *, const char *, Value *, std::string *);
};

// ---- AlibabaCloud::OSS::Json member definitions in stock VA order (OSS jsoncpp.cpp TU, same -O0 flags) ----
// ADDRESS: FIRMWAREEXE 0x002fe338
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13ValueIteratorppEv
AlibabaCloud::OSS::Json::ValueIterator &AlibabaCloud::OSS::Json::ValueIterator::operator++()
{
    increment();
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002fe354
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json13ValueIteratordeEv
Value &AlibabaCloud::OSS::Json::ValueIterator::operator*() const
{
    return deref();
}

// ADDRESS: FIRMWAREEXE 0x003361e8
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json6Reader24getFormatedErrorMessagesEv
std::string AlibabaCloud::OSS::Json::Reader::getFormatedErrorMessages() const
{
    return getFormattedErrorMessages();
}

// Anchored like the Json-scope Reader/OurReader::good above
// (0x002b8f50/0x002bbbac, 28B): stock OSS rows are LIBRARY kind
// with no file= bind, so `rebrew test <file>` scopes to the 46
// bound rows (50 annotations total), but the anchors make the
// file test check these two bodies too (38B each, RELOC-normalized
// match verified).
// errors_.size()==0 at this+0x28, size() call then cmp/ite --
// spelling errors_.empty() would call deque::empty (Json scope
// 28B shape), wrong for OSS 38B shape, so explicit size compare.
// ADDRESS: FIRMWAREEXE 0x003365dc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json6Reader4goodEv
bool AlibabaCloud::OSS::Json::Reader::good() const
{
    return errors_.size() == 0;
}

// ADDRESS: FIRMWAREEXE 0x00338e54
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json9OurReader4goodEv
bool AlibabaCloud::OSS::Json::OurReader::good() const
{
    return errors_.size() == 0;
}

// ADDRESS: FIRMWAREEXE 0x00339d20
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18ValueConstIteratorC1Ev
AlibabaCloud::OSS::Json::ValueConstIterator::ValueConstIterator()
    : ValueIteratorBase()
{
}

// ADDRESS: FIRMWAREEXE 0x00339db0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13ValueIteratorC2Ev
AlibabaCloud::OSS::Json::ValueIterator::ValueIterator()
    : ValueIteratorBase()
{
}

// ADDRESS: FIRMWAREEXE 0x0033ddfc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json4Path11invalidPathERKSsi
void AlibabaCloud::OSS::Json::Path::invalidPath(const std::string &, int)
{
}

// ADDRESS: FIRMWAREEXE 0x0033ea68
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6WriterD0Ev
AlibabaCloud::OSS::Json::Writer::~Writer() {}

// ADDRESS: FIRMWAREEXE 0x0033ead4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10FastWriter23enableYAMLCompatibilityEv
void AlibabaCloud::OSS::Json::FastWriter::enableYAMLCompatibility()
{
    yamlCompatibilityEnabled_ = true;
}

// ADDRESS: FIRMWAREEXE 0x0033eaec
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10FastWriter20dropNullPlaceholdersEv
void AlibabaCloud::OSS::Json::FastWriter::dropNullPlaceholders()
{
    dropNullPlaceholders_ = true;
}

// ADDRESS: FIRMWAREEXE 0x0033eb04
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10FastWriter18omitEndingLineFeedEv
void AlibabaCloud::OSS::Json::FastWriter::omitEndingLineFeed()
{
    omitEndingLineFeed_ = true;
}

// ADDRESS: FIRMWAREEXE 0x003412a0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StreamWriterD0Ev
AlibabaCloud::OSS::Json::StreamWriter::~StreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x00341cf4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12PathArgumentD1Ev
AlibabaCloud::OSS::Json::PathArgument::~PathArgument() {}

// ADDRESS: FIRMWAREEXE 0x00341d44
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10CharReaderD0Ev
AlibabaCloud::OSS::Json::CharReader::~CharReader() {}

// ADDRESS: FIRMWAREEXE 0x00341e00
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10FastWriterD0Ev
AlibabaCloud::OSS::Json::FastWriter::~FastWriter() {}

// ADDRESS: FIRMWAREEXE 0x00341e7c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StyledWriterD0Ev
AlibabaCloud::OSS::Json::StyledWriter::~StyledWriter() {}

// ADDRESS: FIRMWAREEXE 0x00349ee0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json23BuiltStyledStreamWriterD0Ev
AlibabaCloud::OSS::Json::BuiltStyledStreamWriter::~BuiltStyledStreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x00349f48
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13OurCharReaderD0Ev
AlibabaCloud::OSS::Json::OurCharReader::~OurCharReader() {}

// OSS-scope layout guards (mirror of Section 1 Json guards above;
// same canonical Value shape). Emits no code under pinned flags.
#if !defined(__LP64__) && !defined(_WIN64) && __cplusplus >= 201103L
static_assert(sizeof(Value::CZString) == 8, "OSS CZString 8B");
static_assert(offsetof(Value, value_) == 0x00, "OSS Value value_ +0x00");
static_assert(offsetof(Value, bits_) == 0x08, "OSS Value bits_ +0x08");
static_assert(offsetof(Value, comments_) == 0x0c, "OSS Value comments_ +0x0c");
static_assert(offsetof(Value, start_) == 0x10, "OSS Value start_ +0x10");
static_assert(offsetof(Value, limit_) == 0x14, "OSS Value limit_ +0x14");
static_assert(sizeof(Value) == 0x18, "OSS Value 0x18");
static_assert(sizeof(PathArgument) == 0x0c, "OSS PathArgument 0x0c");
#endif

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
