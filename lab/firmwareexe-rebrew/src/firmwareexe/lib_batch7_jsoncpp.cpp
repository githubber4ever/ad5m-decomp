#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string>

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

// 0x002ad71c
static __attribute__((used)) void releasePrefixedStringValue(char *value)
{
    free(value);
}

// 0x002ad730
static __attribute__((used)) void releaseStringValue(char *value, unsigned int length)
{
    (void)length;
    free(value);
}

class Exception {
public:
    virtual ~Exception();
    virtual const char *what() const;
protected:
    std::string msg_;
};

// 0x002adcac (D0Ev)
Exception::~Exception() {}

// 0x002adccc
const char *Exception::what() const
{
    return msg_.c_str();
}

class RuntimeError : public Exception {
public:
    virtual ~RuntimeError();
};
// 0x002b6360 (D0Ev)
RuntimeError::~RuntimeError() {}

class LogicError : public Exception {
public:
    virtual ~LogicError();
};
// 0x002b6310 (D0Ev)
LogicError::~LogicError() {}

class Value {
public:
    Value &operator=(Value &&other);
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

// 0x002ae6ec
Value &Value::operator=(Value &&other)
{
    other.swap(*this);
    return *this;
}

// 0x002aeacc
bool Value::operator>(const Value &other) const
{
    return other < *this;
}

// 0x002af774
LargestInt Value::asLargestInt() const
{
    return asInt64();
}

// 0x002af790
LargestUInt Value::asLargestUInt() const
{
    return asUInt64();
}

// 0x002b14e8
bool Value::isNull() const
{
    return type() == nullValue;
}

// 0x002b150c
bool Value::isBool() const
{
    return type() == booleanValue;
}

// 0x002b1894
bool Value::isNumeric() const
{
    return isDouble();
}

// 0x002b18ac
bool Value::isString() const
{
    return type() == stringValue;
}

// 0x002b18d0
bool Value::isArray() const
{
    return type() == arrayValue;
}

// 0x002b18f4
bool Value::isObject() const
{
    return type() == objectValue;
}

class ValueIteratorBase {
public:
    ValueIteratorBase();
private:
    void *current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    ValueConstIterator();
};

// 0x002adaa8 (C2Ev)
ValueConstIterator::ValueConstIterator()
    : ValueIteratorBase()
{
}

class ValueIterator : public ValueIteratorBase {
public:
    ValueIterator();
};

// 0x002adb38 (C2Ev)
ValueIterator::ValueIterator()
    : ValueIteratorBase()
{
}

class PathArgument {
public:
    ~PathArgument();
private:
    std::string key_;
};

// 0x002b269c (D1Ev)
PathArgument::~PathArgument() {}

class Path {
public:
    static void invalidPath(const std::string &path, int location);
};

// 0x002b214c
void Path::invalidPath(const std::string &path, int location)
{
    (void)path;
    (void)location;
}

class Reader {
public:
    std::string getFormatedErrorMessages() const;
    std::string getFormattedErrorMessages() const;
};

// 0x002b8ac8
std::string Reader::getFormatedErrorMessages() const
{
    return getFormattedErrorMessages();
}

class CharReader {
public:
    virtual ~CharReader();
};
// 0x002bcb04 (D0Ev)
CharReader::~CharReader() {}

class OurCharReader : public CharReader {
public:
    virtual ~OurCharReader();
};
// 0x002c24d4 (D0Ev)
OurCharReader::~OurCharReader() {}

class Writer {
public:
    virtual ~Writer();
};
// 0x002c3074 (D0Ev)
Writer::~Writer() {}

class StyledWriter : public Writer {
public:
    virtual ~StyledWriter();
};
// 0x002c7050 (D0Ev)
StyledWriter::~StyledWriter() {}

class StreamWriter {
public:
    virtual ~StreamWriter();
};
// 0x002c5da0 (D0Ev)
StreamWriter::~StreamWriter() {}

class BuiltStyledStreamWriter : public StreamWriter {
public:
    virtual ~BuiltStyledStreamWriter();
};
// 0x002c6fe0 (D0Ev)
BuiltStyledStreamWriter::~BuiltStyledStreamWriter() {}

} // namespace Json

namespace AlibabaCloud {
namespace OSS {
namespace Json {

// 0x0033a0b8
static __attribute__((used)) void releasePrefixedStringValue(char *value)
{
    free(value);
}

// 0x0033a0cc
static __attribute__((used)) void releaseStringValue(char *value, unsigned int length)
{
    (void)length;
    free(value);
}

class Value;

class ValueIteratorBase {
public:
    ValueIteratorBase();
    void increment();
    Value &deref() const;
private:
    void *current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    ValueConstIterator();
};

// 0x00339d20 (C1Ev)
ValueConstIterator::ValueConstIterator()
    : ValueIteratorBase()
{
}

class ValueIterator : public ValueIteratorBase {
public:
    ValueIterator();
    ValueIterator &operator++();
    Value &operator*() const;
};

// 0x00339db0 (C2Ev)
ValueIterator::ValueIterator()
    : ValueIteratorBase()
{
}

// 0x002fe338
ValueIterator &ValueIterator::operator++()
{
    increment();
    return *this;
}

// 0x002fe354
Value &ValueIterator::operator*() const
{
    return deref();
}

class PathArgument {
public:
    ~PathArgument();
private:
    std::string key_;
};

// 0x00341cf4 (D1Ev)
PathArgument::~PathArgument() {}

class Path {
public:
    void invalidPath(const std::string &path, int location);
};

// 0x0033ddfc
void Path::invalidPath(const std::string &path, int location)
{
    (void)path;
    (void)location;
}

class Reader {
public:
    std::string getFormatedErrorMessages() const;
    std::string getFormattedErrorMessages() const;
};

// 0x003361e8
std::string Reader::getFormatedErrorMessages() const
{
    return getFormattedErrorMessages();
}

class Writer {
public:
    virtual ~Writer();
};
// 0x0033ea68 (D0Ev)
Writer::~Writer() {}

class FastWriter : public Writer {
public:
    virtual ~FastWriter();
    void enableYAMLCompatibility();
    void dropNullPlaceholders();
    void omitEndingLineFeed();
private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};

// 0x00341e00 (D0Ev)
FastWriter::~FastWriter() {}

// 0x0033ead4
void FastWriter::enableYAMLCompatibility()
{
    yamlCompatiblityEnabled_ = true;
}

// 0x0033eaec
void FastWriter::dropNullPlaceholders()
{
    dropNullPlaceholders_ = true;
}

// 0x0033eb04
void FastWriter::omitEndingLineFeed()
{
    omitEndingLineFeed_ = true;
}

class StyledWriter : public Writer {
public:
    virtual ~StyledWriter();
};
// 0x00341e7c (D0Ev)
StyledWriter::~StyledWriter() {}

class StreamWriter {
public:
    virtual ~StreamWriter();
};
// 0x003412a0 (D0Ev)
StreamWriter::~StreamWriter() {}

class BuiltStyledStreamWriter : public StreamWriter {
public:
    virtual ~BuiltStyledStreamWriter();
};
// 0x00349ee0 (D0Ev)
BuiltStyledStreamWriter::~BuiltStyledStreamWriter() {}

class CharReader {
public:
    virtual ~CharReader();
};
// 0x00341d44 (D0Ev)
CharReader::~CharReader() {}

class OurCharReader : public CharReader {
public:
    virtual ~OurCharReader();
};
// 0x00349f48 (D0Ev)
OurCharReader::~OurCharReader() {}

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
