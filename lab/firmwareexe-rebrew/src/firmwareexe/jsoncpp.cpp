#include <stdint.h>
#include <stddef.h>

namespace Json {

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

// ADDRESS: FIRMWAREEXE 0x002b25fc
StaticString::StaticString(const char *czstring)
    : c_str_(czstring)
{
}

// ADDRESS: FIRMWAREEXE 0x002b2618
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
            unsigned int index_;
            StringStorage storage_;
        };

        CZString(CZString &&other);
        CZString &operator=(const CZString &other);
        CZString &operator=(CZString &&other);
        unsigned int index() const;
        const char *data() const;
        unsigned int length() const;
        bool isStaticString() const;
    };

    struct CommentInfo {
        char *comment_;
        CommentInfo();
    };

    uint64_t value_;         // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;  // +0x09 bit 0
    } bits_;
    CommentInfo *comments_;  // +0x0c
    int start_;              // +0x10
    int limit_;              // +0x14

    ValueType type() const;
    bool hasComment(CommentPlacement placement) const;
    void setOffsetStart(int start);
    void setOffsetLimit(int limit);
    int getOffsetStart() const;
    int getOffsetLimit() const;
    void setType(ValueType v);
    bool isAllocated() const;
    void setIsAllocated(bool v);
};

// ADDRESS: FIRMWAREEXE 0x002adde8
Value::CommentInfo::CommentInfo()
    : comment_(0)
{
}

// ADDRESS: FIRMWAREEXE 0x002ae010
Value::CZString::CZString(CZString &&other)
    : cstr_(other.cstr_), index_(other.index_)
{
    other.cstr_ = 0;
}

// ADDRESS: FIRMWAREEXE 0x002ae0a8
Value::CZString &Value::CZString::operator=(const CZString &other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002ae0d0
Value::CZString &Value::CZString::operator=(CZString &&other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    other.cstr_ = 0;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002ae2a4
unsigned int Value::CZString::index() const
{
    return index_;
}

// ADDRESS: FIRMWAREEXE 0x002ae2bc
const char *Value::CZString::data() const
{
    return cstr_;
}

// ADDRESS: FIRMWAREEXE 0x002ae2d4
unsigned int Value::CZString::length() const
{
    return storage_.length_;
}

// ADDRESS: FIRMWAREEXE 0x002ae2f0
bool Value::CZString::isStaticString() const
{
    return storage_.policy_ == noDuplication;
}

// ADDRESS: FIRMWAREEXE 0x002ae800
ValueType Value::type() const
{
    return static_cast<ValueType>(bits_.value_type_);
}

// ADDRESS: FIRMWAREEXE 0x002b19e8
bool Value::hasComment(CommentPlacement placement) const
{
    if (placement < 0 || placement >= numberOfCommentPlacement)
        return false;
    return comments_ != 0 && comments_[placement].comment_ != 0;
}

// ADDRESS: FIRMWAREEXE 0x002b1ab4
void Value::setOffsetStart(int start)
{
    start_ = start;
}

// ADDRESS: FIRMWAREEXE 0x002b1acc
void Value::setOffsetLimit(int limit)
{
    limit_ = limit;
}

// ADDRESS: FIRMWAREEXE 0x002b1ae4
int Value::getOffsetStart() const
{
    return start_;
}

// ADDRESS: FIRMWAREEXE 0x002b1afc
int Value::getOffsetLimit() const
{
    return limit_;
}

// ADDRESS: FIRMWAREEXE 0x002b2630
void Value::setType(ValueType v)
{
    bits_.value_type_ = static_cast<unsigned char>(v);
}

// ADDRESS: FIRMWAREEXE 0x002b264c
bool Value::isAllocated() const
{
    return bits_.allocated_;
}

// ADDRESS: FIRMWAREEXE 0x002b2674
void Value::setIsAllocated(bool v)
{
    bits_.allocated_ = v;
}

class Features {
public:
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;

    Features();
};

// ADDRESS: FIRMWAREEXE 0x002b6524
Features::Features()
    : allowComments_(true),
      strictRoot_(false),
      allowDroppedNullPlaceholders_(false),
      allowNumericKeys_(false)
{
}

class Reader {
public:
    typedef const char *Location;
    typedef char Char;

    uint8_t pad0[0x54];
    Location begin_;   // +0x54
    Location end_;     // +0x58
    Location current_; // +0x5c

    static bool containsNewLine(Location begin, Location end);
    void skipSpaces();
    bool match(Location pattern, int patternLength);
    Char getNextChar();
    void getLocationLineAndColumn(Location location, int &line, int &column) const;
};

// ADDRESS: FIRMWAREEXE 0x002b65c8
bool Reader::containsNewLine(Location begin, Location end)
{
    for (; begin < end; ++begin)
        if (*begin == '\n' || *begin == '\r')
            return true;
    return false;
}

// ADDRESS: FIRMWAREEXE 0x002b7128
void Reader::skipSpaces()
{
    while (current_ != end_) {
        Char c = *current_;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            ++current_;
        else
            break;
    }
}

// ADDRESS: FIRMWAREEXE 0x002b7170
bool Reader::match(Location pattern, int patternLength)
{
    if (patternLength < 0 || pattern == 0)
        return false;
    if (end_ - current_ < patternLength)
        return false;
    int index = patternLength;
    while (index--)
        if (current_[index] != pattern[index])
            return false;
    current_ += patternLength;
    return true;
}

// ADDRESS: FIRMWAREEXE 0x002b8990
Reader::Char Reader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

// ADDRESS: FIRMWAREEXE 0x002b89c0
void Reader::getLocationLineAndColumn(Location location, int &line, int &column) const
{
    Location current = begin_;
    Location lastLineStart = current;
    line = 0;
    while (current < location && current != end_) {
        Char c = *current++;
        if (c == '\r') {
            if (current != end_ && *current == '\n')
                ++current;
            lastLineStart = current;
            ++line;
        } else if (c == '\n') {
            lastLineStart = current;
            ++line;
        }
    }
    column = int(location - lastLineStart) + 1;
    ++line;
}

class OurReader {
public:
    typedef const char *Location;
    typedef char Char;

    uint8_t pad0[0x54];
    Location begin_;   // +0x54
    Location end_;     // +0x58
    Location current_; // +0x5c

    static bool containsNewLine(Location begin, Location end);
    void skipSpaces();
    bool match(Location pattern, int patternLength);
    Char getNextChar();
    void getLocationLineAndColumn(Location location, int &line, int &column) const;
};

// ADDRESS: FIRMWAREEXE 0x002b8f94
bool OurReader::containsNewLine(Location begin, Location end)
{
    for (; begin < end; ++begin)
        if (*begin == '\n' || *begin == '\r')
            return true;
    return false;
}

// ADDRESS: FIRMWAREEXE 0x002b9c14
void OurReader::skipSpaces()
{
    while (current_ != end_) {
        Char c = *current_;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            ++current_;
        else
            break;
    }
}

// ADDRESS: FIRMWAREEXE 0x002b9c5c
bool OurReader::match(Location pattern, int patternLength)
{
    if (patternLength < 0 || pattern == 0)
        return false;
    if (end_ - current_ < patternLength)
        return false;
    int index = patternLength;
    while (index--)
        if (current_[index] != pattern[index])
            return false;
    current_ += patternLength;
    return true;
}

// ADDRESS: FIRMWAREEXE 0x002bb608
OurReader::Char OurReader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

// ADDRESS: FIRMWAREEXE 0x002bb638
void OurReader::getLocationLineAndColumn(Location location, int &line, int &column) const
{
    Location current = begin_;
    Location lastLineStart = current;
    line = 0;
    while (current < location && current != end_) {
        Char c = *current++;
        if (c == '\r') {
            if (current != end_ && *current == '\n')
                ++current;
            lastLineStart = current;
            ++line;
        } else if (c == '\n') {
            lastLineStart = current;
            ++line;
        }
    }
    column = int(location - lastLineStart) + 1;
    ++line;
}

class FastWriter {
public:
    uint8_t pad0[0x08];
    bool yamlCompatibilityEnabled_; // +0x08
    bool dropNullPlaceholders_;     // +0x09
    bool omitEndingLineFeed_;       // +0x0a

    void enableYAMLCompatibility();
    void dropNullPlaceholders();
    void omitEndingLineFeed();
};

// ADDRESS: FIRMWAREEXE 0x002c30e4
void FastWriter::enableYAMLCompatibility()
{
    yamlCompatibilityEnabled_ = true;
}

// ADDRESS: FIRMWAREEXE 0x002c30fc
void FastWriter::dropNullPlaceholders()
{
    dropNullPlaceholders_ = true;
}

// ADDRESS: FIRMWAREEXE 0x002c3114
void FastWriter::omitEndingLineFeed()
{
    omitEndingLineFeed_ = true;
}

} // namespace Json
