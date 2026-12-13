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

// ADDRESS: FIRMWAREEXE 0x002ad748
ValueIteratorBase::ValueIteratorBase()
    : current_(), isNull_(true)
{
}

// ADDRESS: FIRMWAREEXE 0x002ad768
ValueIteratorBase::ValueIteratorBase(const ObjectIterator &current)
    : current_(current), isNull_(false)
{
}

// ADDRESS: FIRMWAREEXE 0x002ad78c
Value &ValueIteratorBase::deref() const
{
    return current_->second;
}

// ADDRESS: FIRMWAREEXE 0x002ad7a8
void ValueIteratorBase::increment()
{
    ++current_;
}

// ADDRESS: FIRMWAREEXE 0x002ad7be
void ValueIteratorBase::decrement()
{
    --current_;
}

// ADDRESS: FIRMWAREEXE 0x002ad860
void ValueIteratorBase::copy(const ValueIteratorBase &other)
{
    current_ = other.current_;
    isNull_ = other.isNull_;
}

// ADDRESS: FIRMWAREEXE 0x002adac4
ValueConstIterator::ValueConstIterator(const ObjectIterator &current)
    : ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x002adb18
ValueConstIterator &ValueConstIterator::operator=(const ValueIteratorBase &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002adb54
ValueIterator::ValueIterator(const ObjectIterator &current)
    : ValueIteratorBase(current)
{
}

// ADDRESS: FIRMWAREEXE 0x002adc14
ValueIterator &ValueIterator::operator=(const ValueIterator &other)
{
    copy(other);
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002ade04
Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        releaseStringValue(comment_, 0);
}

// ADDRESS: FIRMWAREEXE 0x002ae630
Value::Value(Value &&other)
{
    initBasic(nullValue);
    swap(other);
}

// ADDRESS: FIRMWAREEXE 0x002b10cc
void Value::removeMember(const std::string &key)
{
    removeMember(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x002b14ac
static __attribute__((used)) bool IsIntegral(double d)
{
    double integral_part;
    return modf(d, &integral_part) == 0.0;
}

// ADDRESS: FIRMWAREEXE 0x002b1d1c
PathArgument::PathArgument()
    : key_(), index_(), kind_(kindNone)
{
}

// ADDRESS: FIRMWAREEXE 0x002b1d44
PathArgument::PathArgument(unsigned int index)
    : key_(), index_(index), kind_(kindIndex)
{
}

// ADDRESS: FIRMWAREEXE 0x002b6380
static __attribute__((used)) char getDecimalPoint()
{
    struct lconv *lc = localeconv();
    return lc ? *(lc->decimal_point) : '\0';
}

// ADDRESS: FIRMWAREEXE 0x002b8948
bool Reader::addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x002b8974
Value &Reader::currentValue()
{
    return *(nodes_.top());
}

// ADDRESS: FIRMWAREEXE 0x002bb5c0
bool OurReader::addErrorAndRecover(const std::string &message, Token &token, TokenType skipUntilToken)
{
    addError(message, token);
    return recoverFromError(skipUntilToken);
}

// ADDRESS: FIRMWAREEXE 0x002bb5ec
Value &OurReader::currentValue()
{
    return *(nodes_.top());
}

// ADDRESS: FIRMWAREEXE 0x002bca00
// ADDRESS: FIRMWAREEXE 0x002bca18
// ADDRESS: FIRMWAREEXE 0x002bca30
// ADDRESS: FIRMWAREEXE 0x002bca4c
Reader::ErrorInfo::ErrorInfo() {}
Reader::ErrorInfo::~ErrorInfo() {}
Reader::StructuredError::StructuredError() {}
Reader::StructuredError::~StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x002bcb00
OurReader::ErrorInfo::ErrorInfo() {}
OurReader::ErrorInfo::~ErrorInfo() {}
OurReader::StructuredError::StructuredError() {}
OurReader::StructuredError::~StructuredError() {}

// ADDRESS: FIRMWAREEXE 0x002bcc60
CharReader::Factory::~Factory() {}

// ADDRESS: FIRMWAREEXE 0x002c26e8
std::string valueToString(int value)
{
    return valueToString(LargestInt(value));
}

// ADDRESS: FIRMWAREEXE 0x002c270c
std::string valueToString(unsigned int value)
{
    return valueToString(LargestUInt(value));
}

// ADDRESS: FIRMWAREEXE 0x002c3028
std::string valueToQuotedString(const char *value)
{
    return valueToQuotedStringN(value, strlen(value));
}

// ADDRESS: FIRMWAREEXE 0x002c3eb4
void StyledWriter::writeWithIndent(const std::string &value)
{
    writeIndent();
    document_ += value;
}

// ADDRESS: FIRMWAREEXE 0x002c4bc8
void StyledStreamWriter::writeIndent()
{
    *document_ << '\n' << indentString_;
}

// ADDRESS: FIRMWAREEXE 0x002c4c30
void StyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x002c5a40
void BuiltStyledStreamWriter::indent()
{
    indentString_ += indentation_;
}

// ADDRESS: FIRMWAREEXE 0x002c5e98
StreamWriterBuilder::~StreamWriterBuilder() {}

template <typename T, typename U>
static bool InRange(double d, T min, U max)
{
    return d >= min && d <= max;
}

// ADDRESS: FIRMWAREEXE 0x002b2420
// ADDRESS: FIRMWAREEXE 0x002b2464
// ADDRESS: FIRMWAREEXE 0x002b24a8
// ADDRESS: FIRMWAREEXE 0x002b24f0
template bool InRange<int, int>(double, int, int);
template bool InRange<int, unsigned int>(double, int, unsigned int);
template bool InRange<long long, long long>(double, long long, long long);
template bool InRange<int, unsigned long long>(double, int, unsigned long long);

} // namespace Json
