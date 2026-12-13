// TU layout: Json (jsoncpp) library TU, -O0 -std=gnu++11 (43 rows;
// 35 EXACT + 8 RELOC on retest). Verified in firmwareExe .symtab
// (nm -S): Value/StaticString cluster 0x002b25fc..0x002b2674 is
// contiguous (sole neighbour PathArgument D1 0x002b269c tracked
// elsewhere); Features 0x002b6524..0x002b6584 is contiguous with
// Reader 0x002b65c8; FastWriter 0x002c30e4..0x002c3114 sits between
// FastWriter ctor 0x002c3094 and write 0x002c312c. Anchored definitions VA-ordered
// throughout, except the three CZString move/copy bodies
// (0x002ae010/0x002ae0a8/0x002ae0d0), which carry no ADDRESS anchor:
// their stored names keep a "(CZString&&)"/"(const CZString&)"
// suffix no anchor name can carry, so an anchor makes rebrew skip
// the row (name check). Without anchors the stored rows bind by
// file and test EXACT; re-adding anchors needs a metadata rename
// to the bare names first. Original split (symtab FILE blocks of the
// global-copy twin, Json 0x002ad534..0x002c3114): json_value.cpp FILE
// = iterator/Value/CZString/StaticString/setType block
// (0x002ad7d8..0x002b2674 incl. initBasic 0x002b04a8), json_reader.cpp
// FILE = Features/Reader/OurReader block (0x002b6524..0x002bb638),
// json_writer.cpp FILE = FastWriter block (0x002c30e4..). This TU
// co-locates those three FILE blocks under one -O0 flag set; flag
// boundary: sibling Json batches
// (lib_batch7/8/9_jsoncpp.cpp, jsoncpp_extra.cpp) carry
// -fno-exceptions and their VAs interleave with the ones here (e.g.
// Reader::getNextChar 0x002b8990 sits between lib_batch8
// Reader::currentValue 0x002b8974 and lib_batch7
// Reader::getFormatedErrorMessages 0x002b8ac8); merging across that
// boundary needs a rebrew rebind of those files, not a plain move.

#include <stdint.h>
#include <stddef.h>
#include <map>
#include <stack>
#include <deque>
#include <string>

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

class Value {
public:
    class CZString {
    public:
        enum DuplicationPolicy {
            noDuplication = 0,
            duplicate,
            duplicateOnCopy
        };

        CZString(const CZString &other);
        ~CZString();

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

    typedef std::map<CZString, Value> ObjectValues;

    // Canonical jsoncpp ValueHolder (jsoncpp_extra.cpp,
    // lib_batch8/9_jsoncpp.cpp): union payload +0x00 (8B),
    // bits_ +0x08, comments_ +0x0c, start_ +0x10, limit_ +0x14;
    // sizeof 0x18 on ARM32. uint64_t value_ has identical ARM32
    // offsets but cannot express int_/uint_/real_/bool_/string_/
    // map_ accessors used by sibling TUs; ptrdiff_t (not int)
    // matches initBasic/swap stores at +0x10/+0x14.
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        // Canonical jsoncpp payload (lib_batch9_oss_jsoncpp.cpp,
        // lib_batch8_oss_jsoncpp.cpp Value::ValueHolder): ObjectValues*
        // not void*. Same 4B union slot at +0x00; no map_ access in
        // this TU, so codegen is unchanged.
        ObjectValues *map_;
    } value_;                // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;  // +0x09 bit 0
    } bits_;
    CommentInfo *comments_;  // +0x0c
    ptrdiff_t start_;        // +0x10
    ptrdiff_t limit_;        // +0x14

    Value(unsigned int value);
    Value(const char *begin, const char *end);
    Value(const StaticString &value);

    void initBasic(ValueType type, bool allocated = false);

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

class ValueIteratorBase {
public:
    typedef Value::ObjectValues::iterator ObjectIterator;

    int computeDistance(const ValueIteratorBase &other) const;
    Value key() const;
    unsigned int index() const;
    std::string name() const;
    const char *memberName() const;
    const char *memberName(const char **end) const;

protected:
    ObjectIterator current_;
    bool isNull_;
};

class ValueIterator;

class ValueConstIterator : public ValueIteratorBase {
public:
    explicit ValueConstIterator(const ValueIterator &other);
};

class ValueIterator : public ValueIteratorBase {
public:
    explicit ValueIterator(const ValueIterator &other);
    explicit ValueIterator(const ValueConstIterator &other);
};

// ADDRESS: FIRMWAREEXE 0x002ad7d8
// SYMBOL: _ZNK4Json17ValueIteratorBase15computeDistanceERKS0_
int Json::ValueIteratorBase::computeDistance(const ValueIteratorBase &other) const
{
    if (isNull_ && other.isNull_)
        return 0;
    int dist = 0;
    for (ObjectIterator it = current_; it != other.current_; ++it)
        ++dist;
    return dist;
}

// ADDRESS: FIRMWAREEXE 0x002ad884
// SYMBOL: _ZNK4Json17ValueIteratorBase3keyEv
Json::Value Json::ValueIteratorBase::key() const
{
    Value::CZString czstring = current_->first;
    if (czstring.data()) {
        if (czstring.isStaticString())
            return Value(StaticString(czstring.data()));
        return Value(czstring.data(), czstring.data() + czstring.length());
    }
    return Value(czstring.index());
}

// ADDRESS: FIRMWAREEXE 0x002ad960
// SYMBOL: _ZNK4Json17ValueIteratorBase5indexEv
unsigned int Json::ValueIteratorBase::index() const
{
    Value::CZString czstring = current_->first;
    if (czstring.data() == 0)
        return czstring.index();
    return 0xffffffffU;
}

// ADDRESS: FIRMWAREEXE 0x002ada24
// SYMBOL: _ZNK4Json17ValueIteratorBase10memberNameEv
const char *Json::ValueIteratorBase::memberName() const
{
    const char *name = current_->first.data();
    return name ? name : "Null Value";
}

// ADDRESS: FIRMWAREEXE 0x002ada58
// SYMBOL: _ZNK4Json17ValueIteratorBase10memberNameEPPKc
const char *Json::ValueIteratorBase::memberName(const char **end) const
{
    const char *name = current_->first.data();
    if (!name) {
        *end = 0;
        return 0;
    }
    *end = name + current_->first.length();
    return name;
}

// ADDRESS: FIRMWAREEXE 0x002adae4
// SYMBOL: _ZN4Json18ValueConstIteratorC2ERKNS_13ValueIteratorE
Json::ValueConstIterator::ValueConstIterator(const ValueIterator &other)
    : ValueIteratorBase(other)
{
}

// ADDRESS: FIRMWAREEXE 0x002adbe0
// SYMBOL: _ZN4Json13ValueIteratorC2ERKS0_
Json::ValueIterator::ValueIterator(const ValueIterator &other)
    : ValueIteratorBase(other)
{
}

// ADDRESS: FIRMWAREEXE 0x002adde8
Json::Value::CommentInfo::CommentInfo()
    : comment_(0)
{
}

Json::Value::CZString::CZString(CZString &&other)
    : cstr_(other.cstr_), index_(other.index_)
{
    other.cstr_ = 0;
}

Json::Value::CZString &Json::Value::CZString::operator=(const CZString &other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    return *this;
}

Json::Value::CZString &Json::Value::CZString::operator=(CZString &&other)
{
    cstr_ = other.cstr_;
    index_ = other.index_;
    other.cstr_ = 0;
    return *this;
}

// ADDRESS: FIRMWAREEXE 0x002ae2a4
unsigned int Json::Value::CZString::index() const
{
    return index_;
}

// ADDRESS: FIRMWAREEXE 0x002ae2bc
const char *Json::Value::CZString::data() const
{
    return cstr_;
}

// ADDRESS: FIRMWAREEXE 0x002ae2d4
unsigned int Json::Value::CZString::length() const
{
    return storage_.length_;
}

// ADDRESS: FIRMWAREEXE 0x002ae2f0
bool Json::Value::CZString::isStaticString() const
{
    return storage_.policy_ == noDuplication;
}

// ADDRESS: FIRMWAREEXE 0x002ae800
Json::ValueType Json::Value::type() const
{
    return static_cast<ValueType>(bits_.value_type_);
}

// ADDRESS: FIRMWAREEXE 0x002b04a8
// SYMBOL: _ZN4Json5Value9initBasicENS_9ValueTypeEb
void Json::Value::initBasic(ValueType type, bool allocated)
{
    setType(type);
    setIsAllocated(allocated);
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
}

// ADDRESS: FIRMWAREEXE 0x002b19e8
bool Json::Value::hasComment(CommentPlacement placement) const
{
    return comments_ != 0 && comments_[placement].comment_ != 0;
}

// ADDRESS: FIRMWAREEXE 0x002b1ab4
void Json::Value::setOffsetStart(int start)
{
    start_ = start;
}

// ADDRESS: FIRMWAREEXE 0x002b1acc
void Json::Value::setOffsetLimit(int limit)
{
    limit_ = limit;
}

// ADDRESS: FIRMWAREEXE 0x002b1ae4
int Json::Value::getOffsetStart() const
{
    return start_;
}

// ADDRESS: FIRMWAREEXE 0x002b1afc
int Json::Value::getOffsetLimit() const
{
    return limit_;
}

// ADDRESS: FIRMWAREEXE 0x002b25fc
Json::StaticString::StaticString(const char *czstring)
    : c_str_(czstring)
{
}

// ADDRESS: FIRMWAREEXE 0x002b2618
const char *Json::StaticString::c_str() const
{
    return c_str_;
}

// ADDRESS: FIRMWAREEXE 0x002b2630
void Json::Value::setType(ValueType v)
{
    bits_.value_type_ = static_cast<unsigned char>(v);
}

// ADDRESS: FIRMWAREEXE 0x002b264c
bool Json::Value::isAllocated() const
{
    return bits_.allocated_;
}

// ADDRESS: FIRMWAREEXE 0x002b2674
void Json::Value::setIsAllocated(bool v)
{
    bits_.allocated_ = v;
}

// json_reader.cpp FILE block (0x002b6524..): Features decl grouped
// with its definitions; the Value/StaticString cluster above
// (json_value.cpp FILE block, 0x002ad7d8..0x002b2674) is contiguous.
class Features {
public:
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;

    Features();

    static Features all();
    static Features strictMode();
};

// ADDRESS: FIRMWAREEXE 0x002b6524
Json::Features::Features()
    : allowComments_(true),
      strictRoot_(false),
      allowDroppedNullPlaceholders_(false),
      allowNumericKeys_(false)
{
}

// ADDRESS: FIRMWAREEXE 0x002b6550
// SYMBOL: _ZN4Json8Features3allEv
Json::Features Json::Features::all()
{
    return Features();
}

// ADDRESS: FIRMWAREEXE 0x002b6584
// SYMBOL: _ZN4Json8Features10strictModeEv
Json::Features Json::Features::strictMode()
{
    Features features;
    features.allowComments_ = false;
    features.strictRoot_ = true;
    features.allowDroppedNullPlaceholders_ = false;
    features.allowNumericKeys_ = false;
    return features;
}

class Reader {
public:
    typedef const char *Location;
    typedef char Char;

    struct ErrorInfo {
        // ErrorInfo layout at errors_ elements (lib_batch8_jsoncpp.cpp
        // canonical): token_ +0x00 (type_/start_/end_), message_ +0x0c,
        // extra_ +0x10. Only declared here for the deque element type;
    };
    struct Token {
        unsigned int type_;    // +0x00
        Location start_;       // +0x04
        Location end_;         // +0x08
    };

    // Offset-verified against Reader ctor 0x002b6604 (stackDeque C1
    // move into +0x00, errors deque C1 at +0x28, string C1 at +0x50
    // and +0x68, ptr nulls +0x54..+0x64, features word +0x6c, bool
    // +0x70), parse(const char*,...) 0x002b6860 (document_ assign
    // at +0x50 feeding begin_/end_/current_ +0x54/+0x58/+0x5c,
    // lastValue_ reset +0x60/+0x64, comment_ setComment at +0x68)
    // and getNextChar 0x002b8990 (current_ +0x5c vs end_ +0x58).
    // libstdc++ sizes (Linaro 4.9.4, ARM32): stack/deque 0x28
    // each, string 0x04 (COW), so begin_ lands at +0x54.
    std::stack<Value *> nodes_;          // +0x00 (0x28)
    std::deque<ErrorInfo> errors_;       // +0x28 (0x28; cleared in parse)
    std::string document_;               // +0x50 (0x04)
    Location begin_;                     // +0x54
    Location end_;                       // +0x58
    Location current_;                   // +0x5c
    // readValue 0x002b6d56 stores current_ (+0x5c) to +0x60 and
    // currentValue() to +0x64; readComment 0x002b71e0 loads +0x60
    // as a char* span start, addComment 0x002b7328 loads +0x64 as
    // a Value* (*this+100 -> setComment target). Ctor 0x002b6604
    // zero-inits both words and string-C1s +0x50/+0x68.
    const char *lastValueBegin_;         // +0x60
    Value *lastValue_;                   // +0x64
    std::string comment_;                // +0x68 (0x04; parse
                                         // setComment(this+0x68,...))
    Features features_;                  // +0x6c (4 bools, 4B)
    bool collectComments_;               // +0x70 (parse stores arg)

    static bool containsNewLine(Location begin, Location end);
    void skipSpaces();
    bool match(Location pattern, int patternLength);
    Char getNextChar();
    void getLocationLineAndColumn(Location location, int &line, int &column) const;
};

// ADDRESS: FIRMWAREEXE 0x002b65c8
bool Json::Reader::containsNewLine(Location begin, Location end)
{
    for (; begin < end; ++begin)
        if (*begin == '\n' || *begin == '\r')
            return true;
    return false;
}

// ADDRESS: FIRMWAREEXE 0x002b7128
void Json::Reader::skipSpaces()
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
bool Json::Reader::match(Location pattern, int patternLength)
{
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
Json::Reader::Char Json::Reader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

// ADDRESS: FIRMWAREEXE 0x002b89c0
void Json::Reader::getLocationLineAndColumn(Location location, int &line, int &column) const
{
    Location current = begin_;
    Location lastLineStart = current;
    line = 0;
    while (current < location && current != end_) {
        Char c = *current++;
        if (c == '\r') {
            if (*current == '\n')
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

class OurFeatures {
public:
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

class OurReader {
public:
    typedef const char *Location;
    typedef char Char;

    struct ErrorInfo {
    };
    struct Token {
        unsigned int type_;
        Location start_;
        Location end_;
    };

    // Same verified prefix as Reader (OurReader ctor 0x002b8fd0:
    // stack move +0x00, errors deque +0x28, string C1 +0x50/+0x68,
    // ptr nulls +0x54..+0x64); OurReader tail differs: 12B
    // ldmia/stmia copy of OurFeatures at +0x6c and collectComments
    // bool store at +0x78 (parse 0x002b908c), so no Features word
    // ends at +0x70 here. getNextChar 0x002bb608: +0x58/+0x5c.
    std::stack<Value *> nodes_;          // +0x00 (0x28)
    std::deque<ErrorInfo> errors_;       // +0x28 (0x28)
    std::string document_;               // +0x50 (0x04)
    Location begin_;                     // +0x54
    Location end_;                       // +0x58
    Location current_;                   // +0x5c
    const char *lastValueBegin_;         // +0x60
    Value *lastValue_;                   // +0x64
    std::string comment_;                // +0x68 (0x04)
    OurFeatures features_;               // +0x6c (12B, 12 bools)
    bool collectComments_;               // +0x78

    static bool containsNewLine(Location begin, Location end);
    void skipSpaces();
    bool match(Location pattern, int patternLength);
    Char getNextChar();
    void getLocationLineAndColumn(Location location, int &line, int &column) const;
};

// ADDRESS: FIRMWAREEXE 0x002b8f94
bool Json::OurReader::containsNewLine(Location begin, Location end)
{
    for (; begin < end; ++begin)
        if (*begin == '\n' || *begin == '\r')
            return true;
    return false;
}

// ADDRESS: FIRMWAREEXE 0x002b9c14
void Json::OurReader::skipSpaces()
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
bool Json::OurReader::match(Location pattern, int patternLength)
{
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
Json::OurReader::Char Json::OurReader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

// ADDRESS: FIRMWAREEXE 0x002bb638
void Json::OurReader::getLocationLineAndColumn(Location location, int &line, int &column) const
{
    Location current = begin_;
    Location lastLineStart = current;
    line = 0;
    while (current < location && current != end_) {
        Char c = *current++;
        if (c == '\r') {
            if (*current == '\n')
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

// Binary _ZTIN4Json10FastWriterE (0x6169a0, 12B __si_class_type_info) base
// == _ZTIN4Json6WriterE (0x6169c0): FastWriter : public Writer (slot 4
// __cxa_pure_virtual, lib_batch7_jsoncpp.cpp). Writer ctor 0x002c6a58
// stores only the vptr at +0x00 (no +0x04 slot); FastWriter ctor
// 0x002c3094 string-C1s +0x04 (document_) then zeroes bools at
// +0x08/+0x09/+0x0a. write() 0x002c312c does document_.clear()
// (this+4), writeValue(...), then appends '\n' at [this+10] check.
// Former pad0[0x04] here mimicked document_ (0x04 COW string).
class Writer {
public:
    Writer();
    // Binary _ZTVN4Json6WriterE (0x6168f0, 20B .rodata): NULL, NULL, pure
    // (pure dtor + write); Writer::~Writer defined in
    // lib_batch9_jsoncpp.cpp. Pure dtor keeps FastWriter slot order.
    // write returns std::string by value (.symtab
    // _ZN4Json10FastWriter5writeERKNS_5ValueE @0x2c312c: r0=sret,
    // r1=this, r2=value; copies document_ to sret at end). Was void,
    // conflicting with lib_batch7_jsoncpp.cpp std::string decl.
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;              // +0x04 (0x04 COW string)
    bool yamlCompatibilityEnabled_;     // +0x08
    bool dropNullPlaceholders_;         // +0x09
    bool omitEndingLineFeed_;           // +0x0a

    void enableYAMLCompatibility();
    void dropNullPlaceholders();
    void omitEndingLineFeed();
};

// ADDRESS: FIRMWAREEXE 0x002c30e4
void Json::FastWriter::enableYAMLCompatibility()
{
    yamlCompatibilityEnabled_ = true;
}

// ADDRESS: FIRMWAREEXE 0x002c30fc
void Json::FastWriter::dropNullPlaceholders()
{
    dropNullPlaceholders_ = true;
}

// ADDRESS: FIRMWAREEXE 0x002c3114
void Json::FastWriter::omitEndingLineFeed()
{
    omitEndingLineFeed_ = true;
}

} // namespace Json
