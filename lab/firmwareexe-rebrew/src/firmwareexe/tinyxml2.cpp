#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>

namespace AlibabaCloud {
namespace OSS {
namespace tinyxml2 {

class XMLDocument;
class XMLElement;
class XMLAttribute;
class XMLComment;
class XMLText;
class XMLDeclaration;
class XMLUnknown;

enum Whitespace {
    PRESERVE_WHITESPACE,
    COLLAPSE_WHITESPACE
};

class StrPair {
public:
    enum {
        NEEDS_FLUSH = 0x100
    };

    int _flags;    // +0x00
    char *_start;  // +0x04
    char *_end;    // +0x08

    StrPair();
    void Reset();
    void Set(char *start, char *end, int flags);
    bool Empty() const;
    void SetInternedStr(const char *str);
};

// ADDRESS: FIRMWAREEXE 0x0034e018
StrPair::StrPair()
    : _flags(0), _start(0), _end(0)
{
}

// ADDRESS: FIRMWAREEXE 0x0034e040
void StrPair::Set(char *start, char *end, int flags)
{
    Reset();
    _start = start;
    _end = end;
    _flags = flags | NEEDS_FLUSH;
}

// ADDRESS: FIRMWAREEXE 0x0034e070
bool StrPair::Empty() const
{
    return _start == _end;
}

// ADDRESS: FIRMWAREEXE 0x0034e094
void StrPair::SetInternedStr(const char *str)
{
    Reset();
    _start = const_cast<char *>(str);
}

class XMLVisitor {
public:
    virtual ~XMLVisitor() {}
    virtual bool VisitEnter(const XMLDocument &doc);
    virtual bool VisitExit(const XMLDocument &doc);
    virtual bool VisitEnter(const XMLElement &element, const XMLAttribute *firstAttribute);
    virtual bool VisitExit(const XMLElement &element);
    virtual bool Visit(const XMLDeclaration &declaration);
    virtual bool Visit(const XMLText &text);
    virtual bool Visit(const XMLComment &comment);
    virtual bool Visit(const XMLUnknown &unknown);
};

// ADDRESS: FIRMWAREEXE 0x0034e17c
bool XMLVisitor::VisitEnter(const XMLDocument &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e194
bool XMLVisitor::VisitExit(const XMLDocument &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1ac
bool XMLVisitor::VisitEnter(const XMLElement &, const XMLAttribute *)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1c4
bool XMLVisitor::VisitExit(const XMLElement &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1dc
bool XMLVisitor::Visit(const XMLDeclaration &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1f4
bool XMLVisitor::Visit(const XMLText &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e20c
bool XMLVisitor::Visit(const XMLComment &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e224
bool XMLVisitor::Visit(const XMLUnknown &)
{
    return true;
}

class XMLUtil {
public:
    static bool IsWhiteSpace(char p);
    static bool IsNameStartChar(unsigned char ch);
    static bool IsNameChar(unsigned char ch);
    static bool StringEqual(const char *p, const char *q, int nChar);
    static bool IsUTF8Continuation(const char p);
};

// ADDRESS: FIRMWAREEXE 0x0034e29c
bool XMLUtil::IsWhiteSpace(char p)
{
    return !IsUTF8Continuation(p) && isspace(static_cast<unsigned char>(p));
}

// ADDRESS: FIRMWAREEXE 0x0034e2d8
bool XMLUtil::IsNameStartChar(unsigned char ch)
{
    if (ch >= 128) {
        return true;
    }
    if (isalpha(ch)) {
        return true;
    }
    return ch == ':' || ch == '_';
}

// ADDRESS: FIRMWAREEXE 0x0034e31c
bool XMLUtil::IsNameChar(unsigned char ch)
{
    return IsNameStartChar(ch)
        || isdigit(ch)
        || ch == '.'
        || ch == '-';
}

// ADDRESS: FIRMWAREEXE 0x0034e358
bool XMLUtil::StringEqual(const char *p, const char *q, int nChar)
{
    if (p == q) {
        return true;
    }
    return strncmp(p, q, nChar) == 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e390
bool XMLUtil::IsUTF8Continuation(const char p)
{
    return (p & 0x80) != 0;
}

class XMLNode {
public:
    XMLDocument *_document;  // +0x04
    XMLNode *_parent;        // +0x08
    uint8_t pad0[0x10];
    XMLNode *_firstChild;    // +0x1c
    uint8_t pad1[0x08];
    XMLNode *_next;          // +0x28
    uint8_t pad2[0x08];      // total 0x34

    virtual ~XMLNode() {}
    XMLDocument *GetDocument();
    virtual XMLElement *ToElement();
    virtual XMLText *ToText();
    virtual XMLComment *ToComment();
    virtual XMLDocument *ToDocument();
    virtual XMLDeclaration *ToDeclaration();
    virtual XMLUnknown *ToUnknown();
    virtual const XMLElement *ToElement() const;
    virtual const XMLText *ToText() const;
    virtual const XMLComment *ToComment() const;
    virtual const XMLDocument *ToDocument() const;
    virtual const XMLDeclaration *ToDeclaration() const;
    virtual const XMLUnknown *ToUnknown() const;
    const XMLNode *Parent() const;
    const XMLNode *FirstChild() const;
    XMLNode *FirstChild();
    const XMLNode *NextSibling() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e3ac
XMLDocument *XMLNode::GetDocument()
{
    return _document;
}

// ADDRESS: FIRMWAREEXE 0x0034e3c4
XMLElement *XMLNode::ToElement()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e3d8
XMLText *XMLNode::ToText()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e3ec
XMLComment *XMLNode::ToComment()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e400
XMLDocument *XMLNode::ToDocument()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e414
XMLDeclaration *XMLNode::ToDeclaration()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e428
XMLUnknown *XMLNode::ToUnknown()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e43c
const XMLElement *XMLNode::ToElement() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e450
const XMLText *XMLNode::ToText() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e464
const XMLComment *XMLNode::ToComment() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e478
const XMLDocument *XMLNode::ToDocument() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e48c
const XMLDeclaration *XMLNode::ToDeclaration() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e4a0
const XMLUnknown *XMLNode::ToUnknown() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e4b4
const XMLNode *XMLNode::Parent() const
{
    return _parent;
}

// ADDRESS: FIRMWAREEXE 0x0034e4cc
const XMLNode *XMLNode::FirstChild() const
{
    return _firstChild;
}

// ADDRESS: FIRMWAREEXE 0x0034e4e4
XMLNode *XMLNode::FirstChild()
{
    return _firstChild;
}

// ADDRESS: FIRMWAREEXE 0x0034e4fc
const XMLNode *XMLNode::NextSibling() const
{
    return _next;
}

class XMLText : public XMLNode {
public:
    bool _isCData; // +0x34

    virtual XMLText *ToText();
    virtual const XMLText *ToText() const;
    void SetCData(bool isCData);
    bool CData() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e514
XMLText *XMLText::ToText()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e528
const XMLText *XMLText::ToText() const
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e53c
void XMLText::SetCData(bool isCData)
{
    _isCData = isCData;
}

// ADDRESS: FIRMWAREEXE 0x0034e558
bool XMLText::CData() const
{
    return _isCData;
}

class XMLComment : public XMLNode {
public:
    virtual XMLComment *ToComment();
    virtual const XMLComment *ToComment() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e5f8
XMLComment *XMLComment::ToComment()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e60c
const XMLComment *XMLComment::ToComment() const
{
    return this;
}

class XMLDeclaration : public XMLNode {
public:
    virtual XMLDeclaration *ToDeclaration();
    virtual const XMLDeclaration *ToDeclaration() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e620
XMLDeclaration *XMLDeclaration::ToDeclaration()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e634
const XMLDeclaration *XMLDeclaration::ToDeclaration() const
{
    return this;
}

class XMLUnknown : public XMLNode {
public:
    virtual XMLUnknown *ToUnknown();
    virtual const XMLUnknown *ToUnknown() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e648
XMLUnknown *XMLUnknown::ToUnknown()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e65c
const XMLUnknown *XMLUnknown::ToUnknown() const
{
    return this;
}

class XMLAttribute {
public:
    uint8_t pad0[0x20];
    XMLAttribute *_next; // +0x20

    const XMLAttribute *Next() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e670
const XMLAttribute *XMLAttribute::Next() const
{
    return _next;
}

class XMLElement : public XMLNode {
public:
    enum ElementClosingType {
        OPEN,
        CLOSED,
        CLOSING
    };

    ElementClosingType _closingType; // +0x34
    XMLAttribute *_rootAttribute;    // +0x38

    virtual XMLElement *ToElement();
    virtual const XMLElement *ToElement() const;
    const XMLAttribute *FirstAttribute() const;
    ElementClosingType ClosingType() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e750
XMLElement *XMLElement::ToElement()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e764
const XMLElement *XMLElement::ToElement() const
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e8d4
const XMLAttribute *XMLElement::FirstAttribute() const
{
    return _rootAttribute;
}

// ADDRESS: FIRMWAREEXE 0x0034e8ec
XMLElement::ElementClosingType XMLElement::ClosingType() const
{
    return _closingType;
}

class XMLDocument : public XMLNode {
public:
    bool _writeBOM;              // +0x34
    bool _processEntities;       // +0x35
    uint8_t pad0[0x06];
    Whitespace _whitespaceMode;  // +0x3c

    virtual XMLDocument *ToDocument();
    virtual const XMLDocument *ToDocument() const;
    bool ProcessEntities() const;
    Whitespace WhitespaceMode() const;
    bool HasBOM() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e904
XMLDocument *XMLDocument::ToDocument()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e918
const XMLDocument *XMLDocument::ToDocument() const
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e92c
bool XMLDocument::ProcessEntities() const
{
    return _processEntities;
}

// ADDRESS: FIRMWAREEXE 0x0034e944
Whitespace XMLDocument::WhitespaceMode() const
{
    return _whitespaceMode;
}

// ADDRESS: FIRMWAREEXE 0x0034e95c
bool XMLDocument::HasBOM() const
{
    return _writeBOM;
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
