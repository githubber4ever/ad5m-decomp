#include <stdint.h>
#include <stddef.h>
#include <string.h>

// TU layout: AlibabaCloud::OSS::Json (StaticString, Value::CommentInfo,
// Value::CZString, Value ctors/comparisons/accessors) in VA order.
// Distinct from Json::* in lib_batch9_jsoncpp.cpp (0x002axxxx);
// do not merge across namespaces.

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

// ADDRESS: FIRMWAREEXE 0x00341cdc
const char *StaticString::c_str() const
{
    return c_str_;
}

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

    struct CommentInfo {
        char *comment_;
        CommentInfo();
    };

    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        void *map_;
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

// --- CommentInfo ---

// ADDRESS: FIRMWAREEXE 0x0033a164
Value::CommentInfo::CommentInfo()
    : comment_(0)
{
}

// --- CZString ---

// ADDRESS: FIRMWAREEXE 0x0033a258
Value::CZString::CZString(ArrayIndex index)
    : cstr_(0), index_(index)
{
}

// ADDRESS: FIRMWAREEXE 0x0033a354
Value::CZString::CZString(CZString &&other)
    : cstr_(other.cstr_), index_(other.index_)
{
    other.cstr_ = 0;
}

// ADDRESS: FIRMWAREEXE 0x0033a3ec
Value::CZString &Value::CZString::operator=(const CZString &other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033a414
Value::CZString &Value::CZString::operator=(CZString &&other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    other.cstr_ = 0;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033a598
ArrayIndex Value::CZString::index() const
{
    return index_;
}

// ADDRESS: FIRMWAREEXE 0x0033a5b0
const char *Value::CZString::data() const
{
    return cstr_;
}

// ADDRESS: FIRMWAREEXE 0x0033a5c8
unsigned int Value::CZString::length() const
{
    return storage_.length_;
}

// ADDRESS: FIRMWAREEXE 0x0033a5e4
bool Value::CZString::isStaticString() const
{
    return storage_.policy_ == noDuplication;
}

// --- Value constructors & assignment ---

// ADDRESS: FIRMWAREEXE 0x0033a6c8
Value::Value(Int value)
{
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a6f4
Value::Value(UInt value)
{
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a720
Value::Value(Int64 value)
{
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a74c
Value::Value(UInt64 value)
{
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a778
Value::Value(double value)
{
    initBasic(realValue);
    value_.real_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033a890
Value::Value(const StaticString &value)
{
    initBasic(stringValue);
    value_.string_ = const_cast<char *>(value.c_str());
}

// ADDRESS: FIRMWAREEXE 0x0033a8bc
Value::Value(bool value)
{
    initBasic(booleanValue);
    value_.bool_ = value;
}

// ADDRESS: FIRMWAREEXE 0x0033ab94
Value &Value::operator=(Value other)
{
    swap(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033aca4
void Value::copy(const Value &other)
{
    copyPayload(other);
    comments_ = other.comments_;
    start_ = other.start_;
    limit_ = other.limit_;
}

// --- Value comparisons & type queries ---

// ADDRESS: FIRMWAREEXE 0x0033acd4
ValueType Value::type() const
{
    return static_cast<ValueType>(bits_.value_type_);
}

// ADDRESS: FIRMWAREEXE 0x0033acec
int Value::compare(const Value &other) const
{
    if (*this < other)
        return -1;
    if (*this > other)
        return 1;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0033af40
bool Value::operator<=(const Value &other) const
{
    return !(other < *this);
}

// ADDRESS: FIRMWAREEXE 0x0033af64
bool Value::operator>=(const Value &other) const
{
    return !(*this < other);
}

// ADDRESS: FIRMWAREEXE 0x0033af88
bool Value::operator>(const Value &other) const
{
    return other < *this;
}

// ADDRESS: FIRMWAREEXE 0x0033b18c
bool Value::operator!=(const Value &other) const
{
    return !(*this == other);
}

// ADDRESS: FIRMWAREEXE 0x0033babc
LargestInt Value::asLargestInt() const
{
    return asInt64();
}

// ADDRESS: FIRMWAREEXE 0x0033bad8
LargestUInt Value::asLargestUInt() const
{
    return asUInt64();
}

// ADDRESS: FIRMWAREEXE 0x0033c0e0
Value::operator bool() const
{
    return !isNull();
}

// ADDRESS: FIRMWAREEXE 0x0033c950
Value Value::get(ArrayIndex index, const Value &defaultValue) const
{
    const Value *value = &((*this)[index]);
    return value == &nullSingleton() ? defaultValue : *value;
}

// ADDRESS: FIRMWAREEXE 0x0033c98c
bool Value::isValidIndex(ArrayIndex index) const
{
    return index < size();
}

// ADDRESS: FIRMWAREEXE 0x0033cb38
Value &Value::operator[](const char *key)
{
    return resolveReference(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x0033cb9c
Value &Value::operator[](const StaticString &key)
{
    return resolveReference(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x0033cc60
Value Value::get(const char *begin, const char *end, const Value &defaultValue) const
{
    const Value *found = find(begin, end);
    return !found ? defaultValue : *found;
}

// ADDRESS: FIRMWAREEXE 0x0033cc98
Value Value::get(const char *key, const Value &defaultValue) const
{
    return get(key, key + strlen(key), defaultValue);
}

// ADDRESS: FIRMWAREEXE 0x0033cdcc
bool Value::removeMember(const char *key, Value *removed)
{
    return removeMember(key, key + strlen(key), removed);
}

// ADDRESS: FIRMWAREEXE 0x0033d044
bool Value::isMember(const char *begin, const char *end) const
{
    const Value *value = find(begin, end);
    return 0 != value;
}

// ADDRESS: FIRMWAREEXE 0x0033d070
bool Value::isMember(const char *key) const
{
    return isMember(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x0033d284
bool Value::isNull() const
{
    return bits_.value_type_ == nullValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d2a4
bool Value::isBool() const
{
    return bits_.value_type_ == booleanValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d5dc
bool Value::isDouble() const
{
    return bits_.value_type_ == intValue || bits_.value_type_ == uintValue || bits_.value_type_ == realValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d60c
bool Value::isNumeric() const
{
    return isDouble();
}

// ADDRESS: FIRMWAREEXE 0x0033d624
bool Value::isString() const
{
    return bits_.value_type_ == stringValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d644
bool Value::isArray() const
{
    return bits_.value_type_ == arrayValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d664
bool Value::isObject() const
{
    return bits_.value_type_ == objectValue;
}

// ADDRESS: FIRMWAREEXE 0x0033d704
void Value::setComment(const char *comment, CommentPlacement placement)
{
    setComment(comment, strlen(comment), placement);
}

// ADDRESS: FIRMWAREEXE 0x0033d754
bool Value::hasComment(CommentPlacement placement) const
{
    return comments_ != 0 && comments_[placement].comment_ != 0;
}

// ADDRESS: FIRMWAREEXE 0x0033d804
void Value::setOffsetStart(ptrdiff_t start)
{
    start_ = start;
}

// ADDRESS: FIRMWAREEXE 0x0033d81c
void Value::setOffsetLimit(ptrdiff_t limit)
{
    limit_ = limit;
}

// ADDRESS: FIRMWAREEXE 0x0033d834
ptrdiff_t Value::getOffsetStart() const
{
    return start_;
}

// ADDRESS: FIRMWAREEXE 0x0033d84c
ptrdiff_t Value::getOffsetLimit() const
{
    return limit_;
}

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
