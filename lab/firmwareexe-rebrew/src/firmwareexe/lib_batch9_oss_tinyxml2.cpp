#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace AlibabaCloud {
namespace OSS {
namespace tinyxml2 {

enum XMLError {
    XML_SUCCESS = 0,
    XML_NO_ATTRIBUTE,
    XML_WRONG_ATTRIBUTE_TYPE,
    XML_ERROR_FILE_NOT_FOUND,
    XML_ERROR_FILE_COULD_NOT_BE_OPENED,
    XML_ERROR_FILE_READ_ERROR,
    XML_ERROR_PARSING_ELEMENT,
    XML_ERROR_PARSING_ATTRIBUTE,
    XML_ERROR_PARSING_TEXT,
    XML_ERROR_PARSING_CDATA,
    XML_ERROR_PARSING_COMMENT,
    XML_ERROR_PARSING_DECLARATION,
    XML_ERROR_PARSING_UNKNOWN,
    XML_ERROR_EMPTY_DOCUMENT,
    XML_ERROR_MISMATCHED_ELEMENT,
    XML_ERROR_PARSING,
    XML_CAN_NOT_CONVERT_TEXT,
    XML_NO_TEXT_NODE,
    XML_ELEMENT_DEPTH_EXCEEDED,
    XML_ERROR_COUNT
};

class XMLDocument;
class XMLNode;
class XMLElement;
class XMLComment;
class XMLText;
class XMLDeclaration;
class XMLUnknown;

template<bool>
struct LongFitsIntoSizeTMinusOne {
    static bool Fits(unsigned long value) {
        return value < static_cast<size_t>(-1);
    }
};

// ADDRESS: FIRMWAREEXE 0x0034f1dc
template struct LongFitsIntoSizeTMinusOne<true>;

class XMLUtil {
public:
    static void ToStr(int v, char* buffer, int bufferSize);
    static void ToStr(unsigned v, char* buffer, int bufferSize);
    static void ToStr(bool v, char* buffer, int bufferSize);
    static void ToStr(float v, char* buffer, int bufferSize);
    static void ToStr(double v, char* buffer, int bufferSize);
    static void ToStr(int64_t v, char* buffer, int bufferSize);
    static bool ToInt(const char* str, int* value);
    static bool ToUnsigned(const char* str, unsigned* value);
    static bool ToFloat(const char* str, float* value);
    static bool ToDouble(const char* str, double* value);
};

// ADDRESS: FIRMWAREEXE 0x0034a79c
void XMLUtil::ToStr(int v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%d", v);
}

// ADDRESS: FIRMWAREEXE 0x0034a7c0
void XMLUtil::ToStr(unsigned v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%u", v);
}

void XMLUtil::ToStr(bool v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%d", v ? 1 : 0);
}

// ADDRESS: FIRMWAREEXE 0x0034a824
void XMLUtil::ToStr(float v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%.8g", v);
}

// ADDRESS: FIRMWAREEXE 0x0034a858
void XMLUtil::ToStr(double v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%.17g", v);
}

// ADDRESS: FIRMWAREEXE 0x0034a888
void XMLUtil::ToStr(int64_t v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%lld", static_cast<long long>(v));
}

// ADDRESS: FIRMWAREEXE 0x0034a8b8
bool XMLUtil::ToInt(const char* str, int* value) {
    if (sscanf(str, "%d", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a8f4
bool XMLUtil::ToUnsigned(const char* str, unsigned* value) {
    if (sscanf(str, "%u", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a9b8
bool XMLUtil::ToFloat(const char* str, float* value) {
    if (sscanf(str, "%f", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a9f4
bool XMLUtil::ToDouble(const char* str, double* value) {
    if (sscanf(str, "%lf", value) == 1) {
        return true;
    }
    return false;
}

class StrPair {
public:
    enum { NEEDS_DELETE = 0x200 };
    void Reset();
private:
    int _flags;
    char* _start;
    char* _end;
};

// ADDRESS: FIRMWAREEXE 0x00349ff0
void StrPair::Reset() {
    if (_flags & NEEDS_DELETE) {
        delete[] _start;
        _start = 0;
        _end = 0;
    }
    _flags = 0;
    _start = 0;
    _end = 0;
}

class XMLNode {
public:
    explicit XMLNode(XMLDocument* doc);
    virtual ~XMLNode();
    const char* Value() const;
protected:
    uint8_t pad_[48];
};

class __attribute__((visibility("hidden"))) XMLComment : public XMLNode {
public:
    explicit XMLComment(XMLDocument* doc);
    virtual ~XMLComment();
};

// ADDRESS: FIRMWAREEXE 0x0034b6a8
XMLComment::XMLComment(XMLDocument* doc) : XMLNode(doc) {}

// ADDRESS: FIRMWAREEXE 0x0034b6d4
XMLComment::~XMLComment() {}

class __attribute__((visibility("hidden"))) XMLDeclaration : public XMLNode {
public:
    explicit XMLDeclaration(XMLDocument* doc);
    virtual ~XMLDeclaration();
};

// ADDRESS: FIRMWAREEXE 0x0034b820
XMLDeclaration::XMLDeclaration(XMLDocument* doc) : XMLNode(doc) {}

// ADDRESS: FIRMWAREEXE 0x0034b84c
XMLDeclaration::~XMLDeclaration() {}

class __attribute__((visibility("hidden"))) XMLUnknown : public XMLNode {
public:
    explicit XMLUnknown(XMLDocument* doc);
    virtual ~XMLUnknown();
};

// ADDRESS: FIRMWAREEXE 0x0034b998
XMLUnknown::XMLUnknown(XMLDocument* doc) : XMLNode(doc) {}

// ADDRESS: FIRMWAREEXE 0x0034b9c4
XMLUnknown::~XMLUnknown() {}

class __attribute__((visibility("hidden"))) XMLText : public XMLNode {
public:
    explicit XMLText(XMLDocument* doc);
    virtual ~XMLText();
    bool CData() const;
private:
    bool _isCData;
};

// ADDRESS: FIRMWAREEXE 0x0034e570
XMLText::XMLText(XMLDocument* doc) : XMLNode(doc), _isCData(false) {}

// ADDRESS: FIRMWAREEXE 0x0034e5a4
XMLText::~XMLText() {}

bool XMLText::CData() const {
    return _isCData;
}

class XMLVisitor {
public:
    XMLVisitor();
    virtual ~XMLVisitor();
};

// ADDRESS: FIRMWAREEXE 0x0034eadc
XMLVisitor::XMLVisitor() {}

// ADDRESS: FIRMWAREEXE 0x0034e130
XMLVisitor::~XMLVisitor() {}

class XMLPrinter : public XMLVisitor {
public:
    void Write(const char* data, size_t size);
    void Write(const char* data);
    void PushText(const char* text, bool cdata);
    void PushComment(const char* comment);
    void PushDeclaration(const char* value);
    void PushUnknown(const char* value);
    void CloseElement(bool compactMode);
    virtual bool VisitEnter(const XMLDocument& doc);
    virtual bool VisitExit(const XMLElement& element);
    virtual bool Visit(const XMLText& text);
    virtual bool Visit(const XMLComment& comment);
    virtual bool Visit(const XMLDeclaration& declaration);
    virtual bool Visit(const XMLUnknown& unknown);
private:
    uint8_t pad_[64];
};

// ADDRESS: FIRMWAREEXE 0x0034eab8
void XMLPrinter::Write(const char* data) {
    Write(data, strlen(data));
}

// ADDRESS: FIRMWAREEXE 0x0034dfa0
bool XMLPrinter::Visit(const XMLComment& comment) {
    PushComment(comment.Value());
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034dfc8
bool XMLPrinter::Visit(const XMLDeclaration& declaration) {
    PushDeclaration(declaration.Value());
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034dff0
bool XMLPrinter::Visit(const XMLUnknown& unknown) {
    PushUnknown(unknown.Value());
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034df70
bool XMLPrinter::Visit(const XMLText& text) {
    PushText(text.Value(), text.CData());
    return true;
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
