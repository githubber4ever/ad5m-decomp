#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <deque>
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

static __attribute__((used)) void releasePrefixedStringValue(char *value);
static __attribute__((used)) void releaseStringValue(char *value, unsigned int length);

} // namespace Json

// ADDRESS: FIRMWAREEXE 0x002ad71c
// SYMBOL: _ZN4JsonL26releasePrefixedStringValueEPc
static __attribute__((used)) void Json::releasePrefixedStringValue(char *value)
{
    free(value);
}

// ADDRESS: FIRMWAREEXE 0x002ad730
// SYMBOL: _ZN4JsonL18releaseStringValueEPcj
static __attribute__((used)) void Json::releaseStringValue(char *value, unsigned int length)
{
    (void)length;
    free(value);
}

namespace Json {

class Exception {
public:
    virtual ~Exception();
    virtual const char *what() const;
protected:
    std::string msg_;
};

// ADDRESS: FIRMWAREEXE 0x002adcac
// SYMBOL: _ZN4Json9ExceptionD0Ev
Json::Exception::~Exception() {}

// ADDRESS: FIRMWAREEXE 0x002adccc
// SYMBOL: _ZNK4Json9Exception4whatEv
const char *Json::Exception::what() const
{
    return msg_.c_str();
}

class RuntimeError : public Exception {
public:
    virtual ~RuntimeError();
};
// ADDRESS: FIRMWAREEXE 0x002b6360
// SYMBOL: _ZN4Json12RuntimeErrorD0Ev
Json::RuntimeError::~RuntimeError() {}

class LogicError : public Exception {
public:
    virtual ~LogicError();
};
// ADDRESS: FIRMWAREEXE 0x002b6310
// SYMBOL: _ZN4Json10LogicErrorD0Ev
Json::LogicError::~LogicError() {}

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

// ADDRESS: FIRMWAREEXE 0x002ae6ec
// SYMBOL: _ZN4Json5ValueaSEOS0_
Value &Json::Value::operator=(Value &&other)
{
    other.swap(*this);
    return *this;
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
    void increment();
    void decrement();
    void copy(const ValueIteratorBase &other);
    Value &deref() const;
private:
    void *current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    ValueConstIterator();
};

// ADDRESS: FIRMWAREEXE 0x002adaa8
// SYMBOL: _ZN4Json18ValueConstIteratorC2Ev
Json::ValueConstIterator::ValueConstIterator()
    : ValueIteratorBase()
{
}

class ValueIterator : public ValueIteratorBase {
public:
    ValueIterator();
    // Declared-only here (bodies in lib_batch8_jsoncpp.cpp):
    // binary _ZN4Json13ValueIteratorppEv /
    // _ZNK4Json13ValueIteratordeEv, as in the OSS scope below.
    ValueIterator &operator++();
    Value &operator*() const;
};

// ADDRESS: FIRMWAREEXE 0x002adb38
// SYMBOL: _ZN4Json13ValueIteratorC2Ev
Json::ValueIterator::ValueIterator()
    : ValueIteratorBase()
{
}

class PathArgument {
public:
    ~PathArgument();
private:
    std::string key_;
};

// ADDRESS: FIRMWAREEXE 0x002b269c
// SYMBOL: _ZN4Json12PathArgumentD1Ev
Json::PathArgument::~PathArgument() {}

class Path {
public:
    static void invalidPath(const std::string &path, int location);
};

// ADDRESS: FIRMWAREEXE 0x002b214c
// SYMBOL: _ZN4Json4Path11invalidPathERKSsi
void Json::Path::invalidPath(const std::string &path, int location)
{
    (void)path;
    (void)location;
}

// Json::Features::all (0x002b6550) / strictMode (0x002b6584) are owned
// by jsoncpp.cpp (the -O0 -std=gnu++11 Json TU whose source_hash earns
// those RELOC rows, with Features::Features at 0x002b6524 in VA order).
// The identical copies formerly here were duplicate VA annotations
// across TUs; this -fno-exceptions TU neither needs nor defines them.

class Reader {
public:
    struct ErrorInfo {
        std::string message_;
    };
    bool good() const;
    std::string getFormatedErrorMessages() const;
    std::string getFormattedErrorMessages() const;

private:
    // errors_ deque at +0x28 (Reader::good 0x2b8f50 loads this+0x28).
    uint8_t pad_28[0x28];
    std::deque<ErrorInfo> errors_;
};

// ADDRESS: FIRMWAREEXE 0x002b8f50
// SYMBOL: _ZNK4Json6Reader4goodEv
bool Json::Reader::good() const
{
    return errors_.empty();
}

// ADDRESS: FIRMWAREEXE 0x002b8ac8
// SYMBOL: _ZNK4Json6Reader24getFormatedErrorMessagesEv
std::string Json::Reader::getFormatedErrorMessages() const
{
    return getFormattedErrorMessages();
}

class OurReader {
public:
    struct ErrorInfo {
        std::string message_;
    };
    bool good() const;

private:
    uint8_t pad_28[0x28];
    std::deque<ErrorInfo> errors_;
};

// ADDRESS: FIRMWAREEXE 0x002bbbac
// SYMBOL: _ZNK4Json9OurReader4goodEv
bool Json::OurReader::good() const
{
    return errors_.empty();
}

class CharReader {
public:
    virtual ~CharReader();
    // firmwareExe _ZTVN4Json10CharReaderE slot 4 is __cxa_pure_virtual
    // (abstract); OurCharReader::parse overrides it at the same slot.
    virtual bool parse(const char *, const char *, Value *, std::string *) = 0;
};
// ADDRESS: FIRMWAREEXE 0x002bcb04
// SYMBOL: _ZN4Json10CharReaderD0Ev
Json::CharReader::~CharReader() {}

class OurCharReader : public CharReader {
public:
    virtual ~OurCharReader();
    bool parse(const char *, const char *, Value *, std::string *);
};
// ADDRESS: FIRMWAREEXE 0x002c24d4
// SYMBOL: _ZN4Json13OurCharReaderD0Ev
Json::OurCharReader::~OurCharReader() {}

class Writer {
public:
    virtual ~Writer();
    // firmwareExe _ZTVN4Json6WriterE slot 4 is __cxa_pure_virtual
    // (abstract); FastWriter/StyledWriter::write override it there.
    virtual std::string write(const Value &) = 0;
};
// ADDRESS: FIRMWAREEXE 0x002c3074
// SYMBOL: _ZN4Json6WriterD0Ev
Json::Writer::~Writer() {}

class StyledWriter : public Writer {
public:
    virtual ~StyledWriter();
};
// ADDRESS: FIRMWAREEXE 0x002c7050
// SYMBOL: _ZN4Json12StyledWriterD0Ev
Json::StyledWriter::~StyledWriter() {}

class StreamWriter {
public:
    virtual ~StreamWriter();
};
// ADDRESS: FIRMWAREEXE 0x002c5da0
// SYMBOL: _ZN4Json12StreamWriterD0Ev
Json::StreamWriter::~StreamWriter() {}

class BuiltStyledStreamWriter : public StreamWriter {
public:
    virtual ~BuiltStyledStreamWriter();
};
// ADDRESS: FIRMWAREEXE 0x002c6fe0
// SYMBOL: _ZN4Json23BuiltStyledStreamWriterD0Ev
Json::BuiltStyledStreamWriter::~BuiltStyledStreamWriter() {}

} // namespace Json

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
static __attribute__((used)) void AlibabaCloud::OSS::Json::releaseStringValue(char *value, unsigned int length)
{
    (void)length;
    free(value);
}

namespace AlibabaCloud { namespace OSS { namespace Json {

class Value;

class ValueIteratorBase {
public:
    ValueIteratorBase();
    // Declared-only (bodies in lib_batch8_jsoncpp.cpp OSS scope):
    // binary _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase4copyERKS2_
    // @0x339af8, _ZN12AlibabaCloud3OSS4Json17ValueIteratorBase9decrementEv
    // @0x339a58, as in the Json scope above.
    void increment();
    void decrement();
    void copy(const ValueIteratorBase &other);
    Value &deref() const;
private:
    void *current_;
    bool isNull_;
};

class ValueConstIterator : public ValueIteratorBase {
public:
    ValueConstIterator();
};

// ADDRESS: FIRMWAREEXE 0x00339d20
// SYMBOL: _ZN12AlibabaCloud3OSS4Json18ValueConstIteratorC1Ev
AlibabaCloud::OSS::Json::ValueConstIterator::ValueConstIterator()
    : ValueIteratorBase()
{
}

class ValueIterator : public ValueIteratorBase {
public:
    ValueIterator();
    ValueIterator &operator++();
    Value &operator*() const;
};

// ADDRESS: FIRMWAREEXE 0x00339db0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13ValueIteratorC2Ev
AlibabaCloud::OSS::Json::ValueIterator::ValueIterator()
    : ValueIteratorBase()
{
}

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

class PathArgument {
public:
    ~PathArgument();
private:
    std::string key_;
};

// ADDRESS: FIRMWAREEXE 0x00341cf4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12PathArgumentD1Ev
AlibabaCloud::OSS::Json::PathArgument::~PathArgument() {}

class Path {
public:
    void invalidPath(const std::string &path, int location);
};

// ADDRESS: FIRMWAREEXE 0x0033ddfc
// SYMBOL: _ZN12AlibabaCloud3OSS4Json4Path11invalidPathERKSsi
void AlibabaCloud::OSS::Json::Path::invalidPath(const std::string &path, int location)
{
    (void)path;
    (void)location;
}

class Reader {
public:
    std::string getFormatedErrorMessages() const;
    std::string getFormattedErrorMessages() const;
};

// ADDRESS: FIRMWAREEXE 0x003361e8
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json6Reader24getFormatedErrorMessagesEv
std::string AlibabaCloud::OSS::Json::Reader::getFormatedErrorMessages() const
{
    return getFormattedErrorMessages();
}

class Writer {
public:
    virtual ~Writer();
    // firmwareExe _ZTVN12AlibabaCloud3OSS4Json6WriterE slot 4 is
    // __cxa_pure_virtual (abstract); FastWriter/StyledWriter override it.
    virtual std::string write(const Value &) = 0;
};
// ADDRESS: FIRMWAREEXE 0x0033ea68
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6WriterD0Ev
AlibabaCloud::OSS::Json::Writer::~Writer() {}

class FastWriter : public Writer {
public:
    virtual ~FastWriter();
    // _ZTVN12AlibabaCloud3OSS4Json10FastWriterE slot 4:
    // FastWriter::write(const Value&) overrides Writer::write.
    std::string write(const Value &);
    void enableYAMLCompatibility();
    void dropNullPlaceholders();
    void omitEndingLineFeed();
private:
    std::string document_;
    // jsoncpp.cpp FastWriter (Json scope): yamlCompatibilityEnabled_
    // bool at +0x08 (document_ ends +0x08); correct spelling per
    // upstream jsoncpp FastWriter member.
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};

// ADDRESS: FIRMWAREEXE 0x00341e00
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10FastWriterD0Ev
AlibabaCloud::OSS::Json::FastWriter::~FastWriter() {}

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

class StyledWriter : public Writer {
public:
    virtual ~StyledWriter();
    std::string write(const Value &);
};
// ADDRESS: FIRMWAREEXE 0x00341e7c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StyledWriterD0Ev
AlibabaCloud::OSS::Json::StyledWriter::~StyledWriter() {}

class StreamWriter {
public:
    virtual ~StreamWriter();
};
// ADDRESS: FIRMWAREEXE 0x003412a0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StreamWriterD0Ev
AlibabaCloud::OSS::Json::StreamWriter::~StreamWriter() {}

class BuiltStyledStreamWriter : public StreamWriter {
public:
    virtual ~BuiltStyledStreamWriter();
};
// ADDRESS: FIRMWAREEXE 0x00349ee0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json23BuiltStyledStreamWriterD0Ev
AlibabaCloud::OSS::Json::BuiltStyledStreamWriter::~BuiltStyledStreamWriter() {}

class CharReader {
public:
    virtual ~CharReader();
    // firmwareExe _ZTVN12AlibabaCloud3OSS4Json10CharReaderE slot 4 is
    // __cxa_pure_virtual (abstract); OurCharReader::parse overrides it.
    virtual bool parse(const char *, const char *, Value *, std::string *) = 0;
};
// ADDRESS: FIRMWAREEXE 0x00341d44
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10CharReaderD0Ev
AlibabaCloud::OSS::Json::CharReader::~CharReader() {}

class OurCharReader : public CharReader {
public:
    virtual ~OurCharReader();
    bool parse(const char *, const char *, Value *, std::string *);
};
// ADDRESS: FIRMWAREEXE 0x00349f48
// SYMBOL: _ZN12AlibabaCloud3OSS4Json13OurCharReaderD0Ev
AlibabaCloud::OSS::Json::OurCharReader::~OurCharReader() {}

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
