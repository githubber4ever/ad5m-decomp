#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <map>
#include <deque>
#include <utility>

namespace Json {

typedef int Int;
typedef unsigned int UInt;
typedef int64_t Int64;
typedef uint64_t UInt64;
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
typedef unsigned int ArrayIndex;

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
    const char *c_str() const { return c_str_; }
private:
    const char *c_str_;
};

class Value {
public:
    class CZString {
    public:
        enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
        CZString(ArrayIndex index);
        void swap(CZString &other);
        const char *cstr_;
        union {
            ArrayIndex index_;
            struct {
                unsigned policy_ : 2;
                unsigned length_ : 30;
            } storage_;
        };
    };

    typedef std::map<CZString, Value> ObjectValues;

    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    };

    Value(Int value);
    Value(UInt value);
    Value(Int64 value);
    Value(UInt64 value);
    Value(double value);
    Value(const StaticString &value);
    Value(bool value);
    Value(const Value &other);

    void initBasic(ValueType type, bool allocated = false);
    void dupPayload(const Value &other);
    void releasePayload();
    void dupMeta(const Value &other);
    void copyPayload(const Value &other);
    void swapPayload(Value &other);

    bool operator<(const Value &other) const;
    bool operator<=(const Value &other) const;
    bool operator>=(const Value &other) const;
    bool operator>(const Value &other) const;
    bool operator==(const Value &other) const;
    bool operator!=(const Value &other) const;

    bool isNull() const;
    operator bool() const;
    ArrayIndex size() const;
    bool isValidIndex(ArrayIndex index) const;

    Value &operator=(const Value &other);
    Value &operator[](ArrayIndex index);
    Value &operator[](const char *key);
    Value &operator[](const std::string &key);
    Value &operator[](const StaticString &key);
    Value &resolveReference(const char *key);
    Value &resolveReference(const char *key, const char *end);
    Value &append(const Value &value);

    const Value *find(const char *begin, const char *end) const;
    bool isMember(const char *key) const;
    bool isMember(const char *begin, const char *end) const;
    bool removeMember(const char *key, Value *removed);
    bool removeMember(const char *begin, const char *end, Value *removed);

    void setComment(const char *comment, size_t len, CommentPlacement placement);
    void setComment(const char *comment, CommentPlacement placement);
    void setComment(const std::string &comment, CommentPlacement placement);

    ValueHolder value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    void *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;
};

// ADDRESS: FIRMWAREEXE 0x002adf14
Value::CZString::CZString(ArrayIndex index) : cstr_(0), index_(index) {}

// ADDRESS: FIRMWAREEXE 0x002ae07c
void Value::CZString::swap(CZString &other) {
    std::swap(cstr_, other.cstr_);
    std::swap(index_, other.index_);
}

// ADDRESS: FIRMWAREEXE 0x002ae3dc
Value::Value(Int value) {
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae408
Value::Value(UInt value) {
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae434
Value::Value(Int64 value) {
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae460
Value::Value(UInt64 value) {
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae48c
Value::Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae5b8
Value::Value(const StaticString &value) {
    initBasic(stringValue);
    value_.string_ = const_cast<char *>(value.c_str());
}

// ADDRESS: FIRMWAREEXE 0x002ae5e4
Value::Value(bool value) {
    initBasic(booleanValue);
    value_.bool_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae60c
Value::Value(const Value &other) {
    dupPayload(other);
    dupMeta(other);
}

// ADDRESS: FIRMWAREEXE 0x002ae738
void Value::copyPayload(const Value &other) {
    releasePayload();
    dupPayload(other);
}

// ADDRESS: FIRMWAREEXE 0x002aea84
bool Value::operator<=(const Value &other) const {
    return !(other < *this);
}

// ADDRESS: FIRMWAREEXE 0x002aeaa8
bool Value::operator>=(const Value &other) const {
    return !(*this < other);
}

// ADDRESS: FIRMWAREEXE 0x002aecec
bool Value::operator!=(const Value &other) const {
    return !(*this == other);
}

// ADDRESS: FIRMWAREEXE 0x002afe38
Value::operator bool() const {
    return !isNull();
}

// ADDRESS: FIRMWAREEXE 0x002b0b28
bool Value::isValidIndex(ArrayIndex index) const {
    return index < size();
}

// ADDRESS: FIRMWAREEXE 0x002b0d1c
Value &Value::operator[](const char *key) {
    return resolveReference(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x002b0d80
Value &Value::operator[](const StaticString &key) {
    return resolveReference(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x002b0da4
Value &Value::append(const Value &value) {
    return (*this)[size()] = value;
}

// ADDRESS: FIRMWAREEXE 0x002b0f88
bool Value::removeMember(const char *key, Value *removed) {
    return removeMember(key, key + strlen(key), removed);
}

// ADDRESS: FIRMWAREEXE 0x002b127c
bool Value::isMember(const char *key) const {
    return isMember(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x002b1998
void Value::setComment(const char *comment, CommentPlacement placement) {
    setComment(comment, strlen(comment), placement);
}

// ADDRESS: FIRMWAREEXE 0x002b19bc
void Value::setComment(const std::string &comment, CommentPlacement placement) {
    setComment(comment.data(), comment.length(), placement);
}

class ValueIteratorBase {
public:
    typedef Value::ObjectValues::iterator ObjectIterator;
    bool isEqual(const ValueIteratorBase &other) const;
protected:
    ObjectIterator current_;
    bool isNull_;
};

// ADDRESS: FIRMWAREEXE 0x002ad830
bool ValueIteratorBase::isEqual(const ValueIteratorBase &other) const {
    if (isNull_) {
        return other.isNull_;
    }
    return current_ == other.current_;
}

class CharReader {
public:
    class Factory {
    public:
        Factory();
        virtual ~Factory();
    };
    CharReader();
    virtual ~CharReader();
};

// ADDRESS: FIRMWAREEXE 0x002bcabc
CharReader::CharReader() {}

// ADDRESS: FIRMWAREEXE 0x002bcadc
CharReader::~CharReader() {}

// ADDRESS: FIRMWAREEXE 0x002bcc18
CharReader::Factory::Factory() {}

class Writer {
public:
    Writer();
    virtual ~Writer();
};

// ADDRESS: FIRMWAREEXE 0x002c6a58
Writer::Writer() {}

// ADDRESS: FIRMWAREEXE 0x002c304c
Writer::~Writer() {}

class StreamWriter {
public:
    class Factory {
    public:
        Factory();
        virtual ~Factory();
    };
    StreamWriter();
    virtual ~StreamWriter();
};

// ADDRESS: FIRMWAREEXE 0x002c5d78
StreamWriter::~StreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x002c6a78
StreamWriter::Factory::Factory() {}

// ADDRESS: FIRMWAREEXE 0x002c5dc0
StreamWriter::Factory::~Factory() {}

class CharReaderBuilder : public CharReader::Factory {
public:
    Value &operator[](const std::string &key);
    Value settings_;
};

// ADDRESS: FIRMWAREEXE 0x002bc2d0
Value &CharReaderBuilder::operator[](const std::string &key) {
    return settings_[key];
}

class StreamWriterBuilder : public StreamWriter::Factory {
public:
    Value &operator[](const std::string &key);
    Value settings_;
};

// ADDRESS: FIRMWAREEXE 0x002c66b0
Value &StreamWriterBuilder::operator[](const std::string &key) {
    return settings_[key];
}

class PathArgument {
public:
    PathArgument(const PathArgument &other);
    PathArgument(PathArgument &&other);
private:
    std::string key_;
    ArrayIndex index_;
    int kind_;
};

// ADDRESS: FIRMWAREEXE 0x002b4cc4
PathArgument::PathArgument(const PathArgument &other) = default;

// ADDRESS: FIRMWAREEXE 0x002b5680
PathArgument::PathArgument(PathArgument &&other) = default;

} // namespace Json
