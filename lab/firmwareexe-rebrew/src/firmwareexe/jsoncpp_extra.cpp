#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <sstream>
#include <cassert>
#include <cstdlib>
#include <string>
#include <map>

// TU layout: one class-owned TU for AlibabaCloud::OSS::Json --
// Value cluster 0x0033a164..0x0033d84c (-O0 -fno-exceptions
// -fPIC, LIBRARY) preceded by its Json::throw*Error helpers
// 0x0033a0e4/0x0033a124 (same jsoncpp TU, per-function -fpic
// below) and followed by StaticString::c_str 0x00341cdc (same
// class, later VA, last by VA order; its StaticString
// declaration stays above class Value, body grouped at end).
// Definitions are VA-ordered & grouped CommentInfo/CZString/
// Value; declarations for sibling-TU bodies (Value dtor etc.)
// stay declarations-only above. Distinct from Json::* in
// lib_batch9_jsoncpp.cpp (0x002axxxx) and from the interleaved
// AlibabaCloud::OSS::Json twins in lib_batch9_oss_jsoncpp.cpp /
// lib_batch8_oss_jsoncpp.cpp (same VAs, non-PIC flags) - do not
// merge across namespaces or across the -fPIC boundary without
// a rebrew rebind.
// STT_FILE audit 2026-12-14: all 52 anchors (0x33a0e4..0x341cdc)
// map to single stock jsoncpp.cpp TU; already class-owned
// (Value/CommentInfo/CZString + StaticString grouped VA-ordered).
// LIBRARY attribution re-verified 2026-12-14: dry-run match-lib
// (default -O2 project flags fails to compile this -O0 TU; stored
// -O0 -std=gnu++11 -fno-exceptions flags required) matches 52
// anchors (22 EXACT + 30 RELOC, 1924B). 50 rows are already
// LIBRARY-bound (note "jsoncpp (aliyun-oss-cpp-sdk)"); the two
// throw*Error rows 0x0033a0e4/0x0033a124 are kindless test verdicts
// (no kind/file/name/note in rebrew-functions.toml), not LIBRARY
// and not FUNCTION mis-tags -- promoting them needs the
// toml-owning lane's metadata CLI write, not this TU. No
// FUNCTION mis-tag, no new row. Probe only; do not --apply.
// LIBRARY re-audit 2026-12-15: throw rows 0x0033a0e4/0x0033a124
// verified kindless (size/cflags/status/similarity only, no
// kind/file/name/note) -- toml-lane metadata CLI write needed,
// still not FUNCTION. Archive probes hit only bound rows.

namespace AlibabaCloud {
namespace OSS {
namespace Json {

typedef int Int;
typedef unsigned int UInt;
typedef int64_t Int64;
typedef uint64_t UInt64;
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
typedef UInt ArrayIndex;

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

enum CommentPlacement {
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

class StaticString {
public:
    explicit StaticString(const char *czstring);
    const char *c_str() const;

private:
    const char *c_str_;
};

class Value {
public:
    class CZString {
    public:
        enum DuplicationPolicy {
            noDuplication = 0,
            duplicate,
            duplicateOnCopy
        };

        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };

        const char *cstr_;
        union {
            ArrayIndex index_;
            StringStorage storage_;
        };

        CZString(ArrayIndex index);
        CZString(CZString &&other);
        CZString &operator=(const CZString &other);
        CZString &operator=(CZString &&other);
        ArrayIndex index() const;
        const char *data() const;
        unsigned int length() const;
        bool isStaticString() const;
    };

    // Canonical set per .symtab (lib_batch9_oss_jsoncpp.cpp:99-103,
    // jsoncpp.cpp:110): ctor here, dtor + setComment in
    // lib_batch8_oss_jsoncpp.cpp (0x0033a180/0x0033a1a8). Declarations
    // only: no CommentInfo body in this TU, so codegen unchanged.
    struct CommentInfo {
        char *comment_; // +0x00
        CommentInfo();
        ~CommentInfo();
        void setComment(const char *text, unsigned int length);
    };

    // Canonical jsoncpp ObjectValues (jsoncpp.cpp:117,
    // lib_batch9_oss_jsoncpp.cpp:93): std::map<CZString, Value>.
    typedef std::map<CZString, Value> ObjectValues;

    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_; // +0x00 (canonical typedef above)
    } value_;                // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;  // +0x09 bit 0
    } bits_;
    CommentInfo *comments_;  // +0x0c
    ptrdiff_t start_;        // +0x10
    ptrdiff_t limit_;        // +0x14

    Value(Int value);
    Value(UInt value);
    Value(Int64 value);
    Value(UInt64 value);
    Value(double value);
    Value(const StaticString &value);
    Value(bool value);
    Value(const Value &other);
    ~Value();

    Value &operator=(Value other);
    void swap(Value &other);
    void copy(const Value &other);
    void copyPayload(const Value &other);

    ValueType type() const;
    bool operator<(const Value &other) const;
    bool operator<=(const Value &other) const;
    bool operator>=(const Value &other) const;
    bool operator>(const Value &other) const;
    bool operator==(const Value &other) const;
    bool operator!=(const Value &other) const;
    int compare(const Value &other) const;

    Int64 asInt64() const;
    UInt64 asUInt64() const;
    LargestInt asLargestInt() const;
    LargestUInt asLargestUInt() const;

    bool isNull() const;
    bool isBool() const;
    bool isDouble() const;
    bool isNumeric() const;
    bool isString() const;
    bool isArray() const;
    bool isObject() const;

    operator bool() const;

    ArrayIndex size() const;
    bool isValidIndex(ArrayIndex index) const;

    const Value &operator[](ArrayIndex index) const;
    Value get(ArrayIndex index, const Value &defaultValue) const;

    Value &operator[](const char *key);
    Value &operator[](const StaticString &key);

    const Value *find(const char *begin, const char *end) const;
    Value get(const char *begin, const char *end, const Value &defaultValue) const;
    Value get(const char *key, const Value &defaultValue) const;

    bool removeMember(const char *begin, const char *end, Value *removed);
    bool removeMember(const char *key, Value *removed);

    bool isMember(const char *begin, const char *end) const;
    bool isMember(const char *key) const;

    void setComment(const char *comment, size_t len, CommentPlacement placement);
    void setComment(const char *comment, CommentPlacement placement);
    bool hasComment(CommentPlacement placement) const;

    void setOffsetStart(ptrdiff_t start);
    void setOffsetLimit(ptrdiff_t limit);
    ptrdiff_t getOffsetStart() const;
    ptrdiff_t getOffsetLimit() const;

    static const Value &nullSingleton();

private:
    void initBasic(ValueType type, bool allocated = false);
    Value &resolveReference(const char *key);
    Value &resolveReference(const char *key, const char *end);
};

// Layout guards: ValueHolder(8B) + bits(4B) + comments/start/limit
// = 0x18 (jsoncpp.cpp canonical Value; offsets at +0x10/+0x14
// are ptrdiff_t, cf. setOffsetStart @0x33d804).
static_assert(sizeof(AlibabaCloud::OSS::Json::Value::ValueHolder) == 8, "ValueHolder 8B");
static_assert(offsetof(AlibabaCloud::OSS::Json::Value, bits_) == 0x08, "Value bits_ +0x08");
static_assert(offsetof(AlibabaCloud::OSS::Json::Value, comments_) == 0x0c, "Value comments_ +0x0c");
static_assert(offsetof(AlibabaCloud::OSS::Json::Value, start_) == 0x10, "Value start_ +0x10");
static_assert(offsetof(AlibabaCloud::OSS::Json::Value, limit_) == 0x14, "Value limit_ +0x14");
static_assert(sizeof(AlibabaCloud::OSS::Json::Value) == 0x18, "Value 0x18");
static_assert(sizeof(AlibabaCloud::OSS::Json::Value::CZString) == 8, "CZString 8B");

// jsoncpp.cpp (JSON_USE_EXCEPTION=0): JSONCPP_NORETURN helpers whose
// bodies are the JSON_FAIL_MESSAGE macro verbatim
// (sdk/src/external/json/json.h:2208): stream msg into an
// ostringstream, assert(false && oss.str().c_str()), then abort().
// The && false short-circuit elides oss.str() even at -O0. Line
// numbers 2713/2717 are the stock JSON_FAIL_MESSAGE call sites.
// Stock TU was -fPIC (ldr/add-pc materialisation, 26 insns); TU
// default is non-PIC, hence per-function optimize("-fpic").
__attribute__((__noreturn__, optimize("-fpic"))) void throwRuntimeError(const std::string &msg);
__attribute__((__noreturn__, optimize("-fpic"))) void throwLogicError(const std::string &msg);

// ADDRESS: FIRMWAREEXE 0x0033a0e4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json17throwRuntimeErrorERKSs
__attribute__((__noreturn__, optimize("-fpic"))) void throwRuntimeError(const std::string &msg)
{
    std::ostringstream oss;
    oss << msg;
#line 2713 "sdk/src/external/jsoncpp.cpp"
    assert(false && oss.str().c_str());
    abort();
}

// ADDRESS: FIRMWAREEXE 0x0033a124
// SYMBOL: _ZN12AlibabaCloud3OSS4Json15throwLogicErrorERKSs
__attribute__((__noreturn__, optimize("-fpic"))) void throwLogicError(const std::string &msg)
{
    std::ostringstream oss;
    oss << msg;
#line 2717 "sdk/src/external/jsoncpp.cpp"
    assert(false && oss.str().c_str());
    abort();
}

// --- CommentInfo ---

// ADDRESS: FIRMWAREEXE 0x0033a164
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value11CommentInfoC2Ev
AlibabaCloud::OSS::Json::Value::CommentInfo::CommentInfo()
    : comment_(0)
{
}

// --- CZString ---

// ADDRESS: FIRMWAREEXE 0x0033a258
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value8CZStringC2Ej
AlibabaCloud::OSS::Json::Value::CZString::CZString(ArrayIndex index)
    : cstr_(0), index_(index)
{
}

// ADDRESS: FIRMWAREEXE 0x0033a354
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value8CZStringC2EOS3_
AlibabaCloud::OSS::Json::Value::CZString::CZString(CZString &&other)
    : cstr_(other.cstr_), index_(other.index_)
{
    other.cstr_ = 0;
}

// ADDRESS: FIRMWAREEXE 0x0033a3ec
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value8CZStringaSERKS3_
AlibabaCloud::OSS::Json::Value::CZString &AlibabaCloud::OSS::Json::Value::CZString::operator=(const CZString &other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033a414
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value8CZStringaSEOS3_
AlibabaCloud::OSS::Json::Value::CZString &AlibabaCloud::OSS::Json::Value::CZString::operator=(CZString &&other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    other.cstr_ = 0;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033a598
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8CZString5indexEv
ArrayIndex AlibabaCloud::OSS::Json::Value::CZString::index() const
{
    return index_;
}

// ADDRESS: FIRMWAREEXE 0x0033a5b0
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8CZString4dataEv
const char *AlibabaCloud::OSS::Json::Value::CZString::data() const
{
    return cstr_;
}

// ADDRESS: FIRMWAREEXE 0x0033a5c8
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8CZString6lengthEv
unsigned int AlibabaCloud::OSS::Json::Value::CZString::length() const
{
    return storage_.length_;
}

// ADDRESS: FIRMWAREEXE 0x0033a5e4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8CZString14isStaticStringEv
bool AlibabaCloud::OSS::Json::Value::CZString::isStaticString() const
{
    return storage_.policy_ == noDuplication;
}

// --- Value constructors & assignment ---

// ADDRESS: FIRMWAREEXE 0x0033a6c8
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1Ei
AlibabaCloud::OSS::Json::Value::Value(Int value)
{
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a6f4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1Ej
AlibabaCloud::OSS::Json::Value::Value(UInt value)
{
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a720
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1Ex
AlibabaCloud::OSS::Json::Value::Value(Int64 value)
{
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a74c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1Ey
AlibabaCloud::OSS::Json::Value::Value(UInt64 value)
{
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a778
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC1Ed
AlibabaCloud::OSS::Json::Value::Value(double value)
{
    initBasic(realValue);
    value_.real_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a890
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC2ERKNS1_12StaticStringE
AlibabaCloud::OSS::Json::Value::Value(const StaticString &value)
{
    initBasic(stringValue);
    value_.string_ = const_cast<char *>(value.c_str());
}

// ADDRESS: FIRMWAREEXE 0x0033a8bc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueC2Eb
AlibabaCloud::OSS::Json::Value::Value(bool value)
{
    initBasic(booleanValue);
    value_.bool_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033ab94
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueaSES2_
Value &AlibabaCloud::OSS::Json::Value::operator=(Value other)
{
    swap(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033aca4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value4copyERKS2_
void AlibabaCloud::OSS::Json::Value::copy(const Value &other)
{
    copyPayload(other);
    comments_ = other.comments_;
    start_ = other.start_;
    limit_ = other.limit_;
}

// --- Value comparisons & type queries ---

// ADDRESS: FIRMWAREEXE 0x0033acd4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value4typeEv
ValueType AlibabaCloud::OSS::Json::Value::type() const
{
    return static_cast<ValueType>(bits_.value_type_);
}

// ADDRESS: FIRMWAREEXE 0x0033acec
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value7compareERKS2_
int AlibabaCloud::OSS::Json::Value::compare(const Value &other) const
{
    if (*this < other)
        return -1;
    if (*this > other)
        return 1;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0033af40
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValueleERKS2_
bool AlibabaCloud::OSS::Json::Value::operator<=(const Value &other) const
{
    return !(other < *this);
}

// ADDRESS: FIRMWAREEXE 0x0033af64
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValuegeERKS2_
bool AlibabaCloud::OSS::Json::Value::operator>=(const Value &other) const
{
    return !(*this < other);
}

// ADDRESS: FIRMWAREEXE 0x0033af88
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValuegtERKS2_
bool AlibabaCloud::OSS::Json::Value::operator>(const Value &other) const
{
    return other < *this;
}

// ADDRESS: FIRMWAREEXE 0x0033b18c
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValueneERKS2_
bool AlibabaCloud::OSS::Json::Value::operator!=(const Value &other) const
{
    return !(*this == other);
}

// ADDRESS: FIRMWAREEXE 0x0033babc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value12asLargestIntEv
LargestInt AlibabaCloud::OSS::Json::Value::asLargestInt() const
{
    return asInt64();
}

// ADDRESS: FIRMWAREEXE 0x0033bad8
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value13asLargestUIntEv
LargestUInt AlibabaCloud::OSS::Json::Value::asLargestUInt() const
{
    return asUInt64();
}

// ADDRESS: FIRMWAREEXE 0x0033c0e0
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5ValuecvbEv
AlibabaCloud::OSS::Json::Value::operator bool() const
{
    return !isNull();
}

// ADDRESS: FIRMWAREEXE 0x0033c950
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value3getEjRKS2_
Value AlibabaCloud::OSS::Json::Value::get(ArrayIndex index, const Value &defaultValue) const
{
    const Value *value = &((*this)[index]);
    return value == &nullSingleton() ? defaultValue : *value;
}

// ADDRESS: FIRMWAREEXE 0x0033c98c
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value12isValidIndexEj
bool AlibabaCloud::OSS::Json::Value::isValidIndex(ArrayIndex index) const
{
    return index < size();
}

// ADDRESS: FIRMWAREEXE 0x0033cb38
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueixEPKc
Value &AlibabaCloud::OSS::Json::Value::operator[](const char *key)
{
    return resolveReference(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x0033cb9c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5ValueixERKNS1_12StaticStringE
Value &AlibabaCloud::OSS::Json::Value::operator[](const StaticString &key)
{
    return resolveReference(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x0033cc60
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value3getEPKcS4_RKS2_
Value AlibabaCloud::OSS::Json::Value::get(const char *begin, const char *end, const Value &defaultValue) const
{
    const Value *found = find(begin, end);
    return !found ? defaultValue : *found;
}

// ADDRESS: FIRMWAREEXE 0x0033cc98
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value3getEPKcRKS2_
Value AlibabaCloud::OSS::Json::Value::get(const char *key, const Value &defaultValue) const
{
    return get(key, key + strlen(key), defaultValue);
}

// ADDRESS: FIRMWAREEXE 0x0033cdcc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value12removeMemberEPKcPS2_
bool AlibabaCloud::OSS::Json::Value::removeMember(const char *key, Value *removed)
{
    return removeMember(key, key + strlen(key), removed);
}

// ADDRESS: FIRMWAREEXE 0x0033d044
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8isMemberEPKcS4_
bool AlibabaCloud::OSS::Json::Value::isMember(const char *begin, const char *end) const
{
    const Value *value = find(begin, end);
    return 0 != value;
}

// ADDRESS: FIRMWAREEXE 0x0033d070
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8isMemberEPKc
bool AlibabaCloud::OSS::Json::Value::isMember(const char *key) const
{
    return isMember(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x0033d284
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value6isNullEv
bool AlibabaCloud::OSS::Json::Value::isNull() const
{
    return bits_.value_type_ == nullValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d2a4
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value6isBoolEv
bool AlibabaCloud::OSS::Json::Value::isBool() const
{
    return bits_.value_type_ == booleanValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d5dc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8isDoubleEv
bool AlibabaCloud::OSS::Json::Value::isDouble() const
{
    return bits_.value_type_ == intValue || bits_.value_type_ == uintValue || bits_.value_type_ == realValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d60c
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value9isNumericEv
bool AlibabaCloud::OSS::Json::Value::isNumeric() const
{
    return isDouble();
}

// ADDRESS: FIRMWAREEXE 0x0033d624
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8isStringEv
bool AlibabaCloud::OSS::Json::Value::isString() const
{
    return bits_.value_type_ == stringValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d644
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value7isArrayEv
bool AlibabaCloud::OSS::Json::Value::isArray() const
{
    return bits_.value_type_ == arrayValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d664
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value8isObjectEv
bool AlibabaCloud::OSS::Json::Value::isObject() const
{
    return bits_.value_type_ == objectValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d704
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value10setCommentEPKcNS1_16CommentPlacementE
void AlibabaCloud::OSS::Json::Value::setComment(const char *comment, CommentPlacement placement)
{
    setComment(comment, strlen(comment), placement);
}

// ADDRESS: FIRMWAREEXE 0x0033d754
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value10hasCommentENS1_16CommentPlacementE
bool AlibabaCloud::OSS::Json::Value::hasComment(CommentPlacement placement) const
{
    return comments_ != 0 && comments_[placement].comment_ != 0;
}

// ADDRESS: FIRMWAREEXE 0x0033d804
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value14setOffsetStartEi
void AlibabaCloud::OSS::Json::Value::setOffsetStart(ptrdiff_t start)
{
    start_ = start;
}

// ADDRESS: FIRMWAREEXE 0x0033d81c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value14setOffsetLimitEi
void AlibabaCloud::OSS::Json::Value::setOffsetLimit(ptrdiff_t limit)
{
    limit_ = limit;
}

// ADDRESS: FIRMWAREEXE 0x0033d834
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value14getOffsetStartEv
ptrdiff_t AlibabaCloud::OSS::Json::Value::getOffsetStart() const
{
    return start_;
}

// ADDRESS: FIRMWAREEXE 0x0033d84c
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json5Value14getOffsetLimitEv
ptrdiff_t AlibabaCloud::OSS::Json::Value::getOffsetLimit() const
{
    return limit_;
}

// --- StaticString (class-owned tail; decl above class Value) ---
// Sole StaticString body in this TU (VA 0x00341cdc, after the
// Value run); kept last by VA order, grouped under its class
// banner instead of trailing the Value comments/offset cluster.

// ADDRESS: FIRMWAREEXE 0x00341cdc
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json12StaticString5c_strEv
const char *AlibabaCloud::OSS::Json::StaticString::c_str() const
{
    return c_str_;
}

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
