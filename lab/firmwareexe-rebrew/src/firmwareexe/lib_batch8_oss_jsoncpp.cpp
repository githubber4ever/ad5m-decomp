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
        const char *cstr_;
        uint32_t storage_;
        bool operator<(const CZString &other) const;
    };

    typedef std::map<CZString, Value> ObjectValues;

    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };

    Value(Value &&other);
    void initBasic(ValueType type, bool allocated = false);
    void swap(Value &other);
    void removeMember(const char *key);
    void removeMember(const std::string &key);

    uint8_t pad_[16];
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
    std::stack<Value *> nodes_;
    uint8_t pad_[0x18];
    const char *begin_;
    const char *end_;
    const char *current_;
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
    std::stack<Value *> nodes_;
    uint8_t pad_[0x18];
    const char *begin_;
    const char *end_;
    const char *current_;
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

class StyledWriter {
public:
    void writeIndent();
    void writeWithIndent(const std::string &value);
private:
    uint8_t pad_[16];
    std::string document_;
};

class StyledStreamWriter {
public:
    void writeIndent();
    void indent();
private:
    uint8_t pad0_[12];
    std::ostream *document_;
    std::string indentString_;
    uint32_t rightMargin_;
    std::string indentation_;
};

class BuiltStyledStreamWriter {
public:
    void indent();
private:
    uint8_t pad0_[20];
    std::string indentString_;
    uint32_t rightMargin_;
    std::string indentation_;
};

class CharReader {
public:
    class Factory {
    public:
        virtual ~Factory();
    };
};

class StreamWriterBuilder {
public:
    virtual ~StreamWriterBuilder();
};

static void releaseStringValue(char *value, unsigned int length);
static std::string valueToQuotedStringN(const char *value, unsigned int length);
std::string valueToString(LargestInt value);
std::string valueToString(LargestUInt value);

// ADDRESS: FIRMWAREEXE 0x003399e0
ValueIteratorBase::ValueIteratorBase()
    : current_(), isNull_(true)
{
}

// ADDRESS: FIRMWAREEXE 0x00339a00
ValueIteratorBase::ValueIteratorBase(const ObjectIterator &current)
    : current_(current), isNull_(false)
{
}

// ADDRESS: FIRMWAREEXE 0x00339a24
Value &ValueIteratorBase::deref() const
{
    return current_->second;
}

// ADDRESS: FIRMWAREEXE 0x00339a40
void ValueIteratorBase::increment()
{
    ++current_;
}

// ADDRESS: FIRMWAREEXE 0x00339a58
void ValueIteratorBase::decrement()
{
    --current_;
}

// ADDRESS: FIRMWAREEXE 0x00339af8
void ValueIteratorBase::copy(const ValueIteratorBase &other)
{
    current_ = other.current_;
    isNull_ = other.isNull_;
}

// ADDRESS: FIRMWAREEXE 0x00339d3c
ValueConstIterator::ValueConstIterator(const ObjectIterator &current)
    : ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x00339d90
ValueConstIterator &ValueConstIterator::operator=(const ValueIteratorBase &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x00339dcc
ValueIterator::ValueIterator(const ObjectIterator &current)
    : ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x00339e70
ValueIterator &ValueIterator::operator=(const ValueIterator &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x0033a180
Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        releaseStringValue(comment_, 0);
}

// ADDRESS: FIRMWAREEXE 0x0033aa90
Value::Value(Value &&other)
{
    initBasic(nullValue);
    swap(other);
}

// ADDRESS: FIRMWAREEXE 0x0033cecc
void Value::removeMember(const std::string &key)
{
    removeMember(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x0033d248
static __attribute__((used)) bool IsIntegral(double d)
{
    double integral_part;
    return modf(d, &integral_part) == 0.0;
}

// ADDRESS: FIRMWAREEXE 0x0033da38
PathArgument::PathArgument()
    : key_(), index_(), kind_(kindNone)
{
}

// ADDRESS: FIRMWAREEXE 0x0033da60
PathArgument::PathArgument(unsigned int index)
    : key_(), index_(index), kind_(kindIndex)
{
}

// ADDRESS: FIRMWAREEXE 0x00333d38
static __attribute__((used)) char getDecimalPoint()
{
    struct lconv *lc = localeconv();
    return lc ? *(lc->decimal_point) : '\0';
}

// ADDRESS: FIRMWAREEXE 0x00336078
bool Reader::addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x003360a4
Value &Reader::currentValue()
{
    return *(nodes_.top());
}

// ADDRESS: FIRMWAREEXE 0x0033890c
bool OurReader::addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x00338938
Value &OurReader::currentValue()
{
    return *(nodes_.top());
}

// ADDRESS: FIRMWAREEXE 0x00341eb8
Reader::ErrorInfo::ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x00341ed4
Reader::ErrorInfo::~ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x00341ef0
Reader::StructuredError::StructuredError() {}
// ADDRESS: FIRMWAREEXE 0x00341f0c
Reader::StructuredError::~StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x00341f28
OurReader::ErrorInfo::ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x00341f44
OurReader::ErrorInfo::~ErrorInfo() {}
// ADDRESS: FIRMWAREEXE 0x00341f60
OurReader::StructuredError::StructuredError() {}
// ADDRESS: FIRMWAREEXE 0x00341f7c
OurReader::StructuredError::~StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x00341d98
CharReader::Factory::~Factory() {}

// ADDRESS: FIRMWAREEXE 0x0033e218
std::string valueToString(int value)
{
    return valueToString(LargestInt(value));
}

// ADDRESS: FIRMWAREEXE 0x0033e23c
std::string valueToString(unsigned int value)
{
    return valueToString(LargestUInt(value));
}

// ADDRESS: FIRMWAREEXE 0x0033ea10
std::string valueToQuotedString(const char *value)
{
    return valueToQuotedStringN(value, strlen(value));
}

// ADDRESS: FIRMWAREEXE 0x0033f6e8
void StyledWriter::writeWithIndent(const std::string &value)
{
    writeIndent();
    document_ += value;
}

// ADDRESS: FIRMWAREEXE 0x00340264
void StyledStreamWriter::writeIndent()
{
    *document_ << '\n' << indentString_;
}

// ADDRESS: FIRMWAREEXE 0x003402cc
void StyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x00340f64
void BuiltStyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x003413a4
StreamWriterBuilder::~StreamWriterBuilder() {}

template <typename T, typename U>
static bool InRange(double d, T min, U max)
{
    return d >= min && d <= max;
}

// ADDRESS: FIRMWAREEXE 0x00341b50
template bool InRange<int, int>(double, int, int);
// ADDRESS: FIRMWAREEXE 0x00341b94
template bool InRange<int, unsigned int>(double, int, unsigned int);
// ADDRESS: FIRMWAREEXE 0x00341bd8
template bool InRange<long long, long long>(double, long long, long long);
// ADDRESS: FIRMWAREEXE 0x00341c20
template bool InRange<int, unsigned long long>(double, int, unsigned long long);

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
