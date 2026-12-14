#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

// TU boundary (consolidation review): one -O0 fragment of the single
// original tinyxml2.cpp TU (AlibabaCloud::OSS::tinyxml2, -O0
// -std=gnu++11 -fno-exceptions per rebrew-functions.toml; 44 bound
// VAs under STT_FILE tinyxml2.cpp -- verified with nm -S: RootElement
// 0x315a68, NextSiblingElement 0x356f70, MemPoolD0 0x34e110 and
// XMLUtil::SkipWhiteSpace 0x34e280 are weak W instantiations emitted
// from this TU but linked among other-TU weak symbols, so their VA
// dips (0x34e280->0x34e110, 0x356f70->0x34ad50, 0x315a68 among the
// 0x34dxxx XMLDocument bodies) are inherent TU-link artifacts, not
// misgrouping; bodies stay grouped by owning class). Flag splits per
// rebrew-functions.toml: tinyxml2_extra.cpp shares this TU's exact
// flags (-O0 -std=gnu++11 -fno-exceptions, non-PIC) and is the only
// flag-compatible merge target, but it and rebrew-functions.toml
// are outside this lane's writable scope, and scope forbids
// creating a new class-owned file; tinyxml2.cpp is -O0 -std=gnu++11
// (exceptions on); lib_batch8_tinyxml2.cpp /
// lib_batch9_oss_tinyxml2.cpp are -O0 -fno-exceptions -fPIC. Merging
// across the PIC/exceptions splits without rebinding file= in
// rebrew-functions.toml would orphan rows, so bodies stay here.
// Keep as one file: do not merge -O0 tinyxml2 with -O2 Qt or -O0-fPIC
// jsoncpp/OSS TUs, do not split per-class (XMLElement/XMLDocument/
// XMLPrinter share StrPair/MemPoolT/DynArray helpers in this TU).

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
class XMLNode;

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

class StrPair {
public:
    int _flags;
    char *_start;
    char *_end;

    ~StrPair();
    void Reset();
};

// ADDRESS: FIRMWAREEXE 0x00349f8c
AlibabaCloud::OSS::tinyxml2::StrPair::~StrPair()
{
    Reset();
}

class XMLUtil {
public:
    static const char *SkipWhiteSpace(const char *p, int *curLineNumPtr);
    static char *SkipWhiteSpace(char *p, int *curLineNumPtr);
};

// ADDRESS: FIRMWAREEXE 0x0034e280
char *AlibabaCloud::OSS::tinyxml2::XMLUtil::SkipWhiteSpace(char *p, int *curLineNumPtr)
{
    return const_cast<char *>(SkipWhiteSpace(const_cast<const char *>(p), curLineNumPtr));
}

template <class T, int INITIAL_SIZE>
class DynArray {
public:
    int Size() const;
    bool Empty() const;
    T &operator[](int i);

private:
    T *_mem;
    T _pool[INITIAL_SIZE];
    int _allocated;
    int _size;
};

template <class T, int INITIAL_SIZE>
int DynArray<T, INITIAL_SIZE>::Size() const
{
    return _size;
}

template <class T, int INITIAL_SIZE>
bool DynArray<T, INITIAL_SIZE>::Empty() const
{
    return _size == 0;
}

template <class T, int INITIAL_SIZE>
T &DynArray<T, INITIAL_SIZE>::operator[](int i)
{
    return _mem[i];
}

class MemPool {
public:
    virtual ~MemPool();
    virtual int ItemSize() const = 0;
    virtual void *Alloc() = 0;
    virtual void Free(void *) = 0;
    virtual void SetTracked() = 0;
    virtual void Clear() = 0;
};

// ADDRESS: FIRMWAREEXE 0x0034e110
AlibabaCloud::OSS::tinyxml2::MemPool::~MemPool() {}

template <int ITEM_SIZE>
class MemPoolT : public MemPool {
public:
    struct Block {
        uint8_t items[ITEM_SIZE];
    };

    virtual ~MemPoolT();
    virtual int ItemSize() const;
    virtual void *Alloc();
    virtual void Free(void *);
    virtual void SetTracked();
    virtual void Clear();

private:
    DynArray<Block *, 10> _blockPtrs;
    void *_root;
    int _currentAllocs;
    int _nAllocs;
    int _maxAllocs;
    int _nUntracked;
};

template <int ITEM_SIZE>
MemPoolT<ITEM_SIZE>::~MemPoolT()
{
}

template <int ITEM_SIZE>
int MemPoolT<ITEM_SIZE>::ItemSize() const
{
    return ITEM_SIZE;
}

template <int ITEM_SIZE>
void *MemPoolT<ITEM_SIZE>::Alloc()
{
    return 0;
}

template <int ITEM_SIZE>
void MemPoolT<ITEM_SIZE>::Free(void *)
{
}

template <int ITEM_SIZE>
void MemPoolT<ITEM_SIZE>::SetTracked()
{
    _nUntracked--;
}

template <int ITEM_SIZE>
void MemPoolT<ITEM_SIZE>::Clear()
{
}

// Explicit instantiations for MemPoolT<40, 52, 56, 60> and DynArray.
// Library attribution (tinyxml2 (aliyun-oss-cpp-sdk), -O0 -fno-exceptions):
// 18 toml-bound rows carry no ADDRESS anchor (explicit template
// instantiations have no single source definition to anchor;
// stacked ADDRESS lines error "address must precede exactly one
// declaration"). D0 @0x34eefc..0x34f148 (MemPoolT<60/40/56/52>)
// and ItemSize/SetTracked/DynArray @0x34f168..0x34fef4 bound by
// symbol in toml only.
template int MemPoolT<52>::ItemSize() const;
template int MemPoolT<56>::ItemSize() const;
template int MemPoolT<40>::ItemSize() const;
template int MemPoolT<60>::ItemSize() const;
template void MemPoolT<52>::SetTracked();
template void MemPoolT<56>::SetTracked();
template void MemPoolT<40>::SetTracked();
template void MemPoolT<60>::SetTracked();
template MemPoolT<52>::~MemPoolT();
template MemPoolT<56>::~MemPoolT();
template MemPoolT<40>::~MemPoolT();
template MemPoolT<60>::~MemPoolT();
template void MemPoolT<52>::Clear();
template void MemPoolT<56>::Clear();
template void MemPoolT<40>::Clear();
template void MemPoolT<60>::Clear();
template int DynArray<XMLNode *, 10>::Size() const;
template XMLNode *&DynArray<XMLNode *, 10>::operator[](int i);
template bool DynArray<MemPoolT<60>::Block *, 10>::Empty() const;
template bool DynArray<MemPoolT<40>::Block *, 10>::Empty() const;
template bool DynArray<MemPoolT<56>::Block *, 10>::Empty() const;
template bool DynArray<MemPoolT<52>::Block *, 10>::Empty() const;

class XMLVisitor {
public:
    virtual ~XMLVisitor();
    virtual bool VisitEnter(const XMLDocument &doc) = 0;
    virtual bool VisitExit(const XMLDocument &doc) = 0;
    virtual bool VisitEnter(const XMLElement &element, const XMLAttribute *attribute) = 0;
    virtual bool VisitExit(const XMLElement &element) = 0;
    virtual bool Visit(const XMLDeclaration &declaration) = 0;
    virtual bool Visit(const XMLText &text) = 0;
    virtual bool Visit(const XMLComment &comment) = 0;
    virtual bool Visit(const XMLUnknown &unknown) = 0;
};

// ADDRESS: FIRMWAREEXE 0x0034e15c
AlibabaCloud::OSS::tinyxml2::XMLVisitor::~XMLVisitor() {}

enum Whitespace {
    PRESERVE_WHITESPACE,
    COLLAPSE_WHITESPACE
};

class XMLNode {
public:
    // Canonical tinyxml2 layout (tinyxml2_extra.cpp / lib_batch9_oss_tinyxml2.cpp
    // XMLNode; offsets proven by _firstChild/_lastChild/_prev/_next walks
    // there): vptr +0x00, then _document +0x04, _parent +0x08,
    // _value(StrPair) +0x0c, _parseLineNum +0x18, _firstChild +0x1c,
    // _lastChild +0x20, _prev +0x24, _next +0x28, _userData +0x2c,
    // _memPool +0x30 (sizeof 0x34). Spelled here so XMLDocument tail
    // offsets (+0x34...) are typed, not pad; NextSiblingElement bodies
    // forward to the const overload exactly as before.
    XMLDocument *_document;  // +0x04
    XMLNode *_parent;        // +0x08
    StrPair _value;          // +0x0c (12B -> 0x18)
    int _parseLineNum;       // +0x18
    XMLNode *_firstChild;    // +0x1c
    XMLNode *_lastChild;     // +0x20
    XMLNode *_prev;          // +0x24
    XMLNode *_next;          // +0x28
    void *_userData;         // +0x2c
    MemPool *_memPool;       // +0x30 (sizeof == 0x34)
    // Stock _ZTVN...XMLNodeE @0x69e040 (80B): slots 0-11 To* (non-const
    // then const), 12-14 pure ShallowClone/ShallowEqual/Accept,
    // 15-16 D1/D0, 17 ParseDeep. Destructor declared after Accept.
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
    virtual XMLNode *ShallowClone(XMLDocument *document) const = 0;
    virtual bool ShallowEqual(const XMLNode *compare) const = 0;
    virtual bool Accept(XMLVisitor *visitor) const = 0;
    virtual ~XMLNode();
    virtual char *ParseDeep(char *p, StrPair *pair, int *curLineNumPtr);
    const XMLElement *FirstChildElement(const char *name = 0) const;
    XMLElement *FirstChildElement(const char *name = 0);
    const XMLElement *NextSiblingElement(const char *name = 0) const;
    XMLElement *NextSiblingElement(const char *name = 0);
};

// ADDRESS: FIRMWAREEXE 0x00356f70
XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::NextSiblingElement(const char *name)
{
    return const_cast<XMLElement *>(const_cast<const XMLNode *>(this)->NextSiblingElement(name));
}

// ADDRESS: FIRMWAREEXE 0x0034ad50
AlibabaCloud::OSS::tinyxml2::XMLNode::~XMLNode() {}

class XMLText : public XMLNode {
public:
    virtual ~XMLText();
};
// ADDRESS: FIRMWAREEXE 0x0034e5d8
AlibabaCloud::OSS::tinyxml2::XMLText::~XMLText() {}

class XMLComment : public XMLNode {
public:
    virtual ~XMLComment();
};
// ADDRESS: FIRMWAREEXE 0x0034b708
AlibabaCloud::OSS::tinyxml2::XMLComment::~XMLComment() {}

class XMLDeclaration : public XMLNode {
public:
    virtual ~XMLDeclaration();
};
// ADDRESS: FIRMWAREEXE 0x0034b880
AlibabaCloud::OSS::tinyxml2::XMLDeclaration::~XMLDeclaration() {}

class XMLUnknown : public XMLNode {
public:
    virtual ~XMLUnknown();
};
// ADDRESS: FIRMWAREEXE 0x0034b9f8
AlibabaCloud::OSS::tinyxml2::XMLUnknown::~XMLUnknown() {}

class XMLElement : public XMLNode {
public:
    virtual ~XMLElement();
};
// ADDRESS: FIRMWAREEXE 0x0034bf00
AlibabaCloud::OSS::tinyxml2::XMLElement::~XMLElement() {}

class XMLAttribute {
public:
    virtual ~XMLAttribute();
};
// ADDRESS: FIRMWAREEXE 0x0034e710
AlibabaCloud::OSS::tinyxml2::XMLAttribute::~XMLAttribute() {}

class XMLDocument : public XMLNode {
public:
    class DepthTracker {
    public:
        explicit DepthTracker(XMLDocument *document);
        ~DepthTracker();
    private:
        XMLDocument *_document;
    };

    virtual ~XMLDocument();
    XMLElement *RootElement();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    void ClearError();
    bool Error() const;
    const char *ErrorName() const;
    static const char *ErrorIDToName(XMLError errorID);
    const char *ErrorStr() const;
    void PrintError() const;
    void SetError(XMLError error, int lineNum, const char *format, ...);
    void PushDepth();
    void PopDepth();

private:
    // XMLNode base (0x34B, typed above) occupies the head; tail per
    // tinyxml2_extra.cpp XMLDocument ctor @0x34cb2c (strb +0x34/+0x35,
    // str +0x38/+0x3c, StrPair at +0x40, str +0x4c/+0x50/+0x54/+0x58):
    // +0x36..0x37 is the alignment hole before _errorID, reproduced by
    // natural enum alignment (no explicit pad needed).
    bool _writeBOM;        // +0x34 (ctor 0x34cb2c strb [r3,#0x34])
    bool _processEntities; // +0x35 (ctor strb [r3,#0x35])
    XMLError _errorID; // +0x38 (Error() ldr [r3,#0x38])
    Whitespace _whitespaceMode;   // +0x3c (ctor str [r3,#0x3c])
    StrPair _errorStr;     // +0x40 (12B upstream mutable StrPair)
    int _errorLineNum;     // +0x4c (upstream)
    char *_charBuffer;     // +0x50 (upstream)
    int _parseCurLineNum;  // +0x54 (upstream)
    int _parsingDepth; // +0x58 (PopDepth ldr/str [r3,#0x58])
};

// ADDRESS: FIRMWAREEXE 0x00315a68
XMLElement *AlibabaCloud::OSS::tinyxml2::XMLDocument::RootElement()
{
    return FirstChildElement();
}

// ADDRESS: FIRMWAREEXE 0x0034cc54
AlibabaCloud::OSS::tinyxml2::XMLDocument::~XMLDocument() {}

// ADDRESS: FIRMWAREEXE 0x0034d3a4
void AlibabaCloud::OSS::tinyxml2::XMLDocument::PrintError() const
{
    printf("%s\n", ErrorStr());
}

// ADDRESS: FIRMWAREEXE 0x0034d3c0
const char *AlibabaCloud::OSS::tinyxml2::XMLDocument::ErrorName() const
{
    return ErrorIDToName(_errorID);
}

// ADDRESS: FIRMWAREEXE 0x0034d478
void AlibabaCloud::OSS::tinyxml2::XMLDocument::PopDepth()
{
    --_parsingDepth;
}

// ADDRESS: FIRMWAREEXE 0x0034e974
void AlibabaCloud::OSS::tinyxml2::XMLDocument::ClearError()
{
    SetError(XML_SUCCESS, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x0034e990
bool AlibabaCloud::OSS::tinyxml2::XMLDocument::Error() const
{
    return _errorID != XML_SUCCESS;
}

// ADDRESS: FIRMWAREEXE 0x0034e9b0
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLDocument::ShallowClone(XMLDocument *document) const
{
    (void)document;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e9c8
bool AlibabaCloud::OSS::tinyxml2::XMLDocument::ShallowEqual(const XMLNode *compare) const
{
    (void)compare;
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034e9e0
AlibabaCloud::OSS::tinyxml2::XMLDocument::DepthTracker::DepthTracker(XMLDocument *document)
{
    this->_document = document;
    document->PushDepth();
}

// ADDRESS: FIRMWAREEXE 0x0034ea00
AlibabaCloud::OSS::tinyxml2::XMLDocument::DepthTracker::~DepthTracker()
{
    _document->PopDepth();
}

class XMLPrinter : public XMLVisitor {
public:
    virtual ~XMLPrinter();
    virtual bool VisitEnter(const XMLDocument &doc);
    virtual bool VisitExit(const XMLDocument &doc);
    virtual bool VisitEnter(const XMLElement &element, const XMLAttribute *attribute);
    virtual bool VisitExit(const XMLElement &element);
    virtual bool Visit(const XMLDeclaration &declaration);
    virtual bool Visit(const XMLText &text);
    virtual bool Visit(const XMLComment &comment);
    virtual bool Visit(const XMLUnknown &unknown);
    virtual void CloseElement(bool compactMode);
    virtual bool CompactMode(const XMLElement &element);
    virtual void PrintSpace(int depth);

private:
    // Upstream XMLPrinter head: XMLVisitor vptr + _elementJustOpened
    // +0x04 (lib_batch8_tinyxml2.cpp SealElementIfJustOpened @0x34db2c
    // ldrb/strb [r3,#4]; re-verified `rebrew binary asm show 0x34db2c
    // --size 40`: ldrb [r3,#4] @0x34db36, strb [r3,#4] @0x34db48) +
    // _stack DynArray<const char*,10> +
    // _firstElement/_fp/_depth/_textDepth/_processEntities = 0x4d;
    // only _compactMode is touched by recovered bodies here
    // (CompactMode ldrb [r3,#0x4d] @0x34ea9c). A prior DynArray-typed
    // attempt regressed CompactMode to NEAR_MATCHING (25/26B); the
    // trivial tail below keeps _compactMode at +0x4d so CompactMode
    // stays EXACT 26/26B (verified by rebrew test).
    bool _elementJustOpened; // +0x04 (SealElementIfJustOpened ldrb/strb [this+4] @0x34db36)
    // _stack DynArray<const char*,10> @+0x08 (52B: _mem/_pool[10]/
    // _allocated/_size, lib_batch8_tinyxml2.cpp DynArray def) modelled
    // as trivial bytes: a DynArray member regressed CompactMode
    // EXACT->NEAR 25/26B (ctor/dtor cleanup emission, verified).
    // Trivial tail fields at upstream offsets (lib_batch8 comment):
    // _firstElement +0x3c, _fp +0x40, _depth +0x44, _textDepth +0x48,
    // _processEntities +0x4c, _compactMode +0x4d (ldrb @0x34eaa8).
    uint8_t pad05_[0x3c - 0x05];          // +0x05..0x3b (_stack blob + align)
    bool _firstElement;                   // +0x3c
    uint8_t pad3d_[0x40 - 0x3d];          // +0x3d..0x3f (align _fp)
    FILE *_fp;                            // +0x40
    int _depth;                           // +0x44
    int _textDepth;                       // +0x48
    bool _processEntities;                // +0x4c
    bool _compactMode; // +0x4d
};

// ADDRESS: FIRMWAREEXE 0x0034ea64
AlibabaCloud::OSS::tinyxml2::XMLPrinter::~XMLPrinter() {}

// ADDRESS: FIRMWAREEXE 0x0034ea84
bool AlibabaCloud::OSS::tinyxml2::XMLPrinter::VisitExit(const XMLDocument &doc)
{
    (void)doc;
    return true;
}

// XMLPrinter::VisitEnter/Visit/CloseElement/PrintSpace bodies live in
// lib_batch8_tinyxml2.cpp/lib_batch9_oss_tinyxml2.cpp (-fPIC split, VA
// 0x34d6a0..0x34df70, own ADDRESS anchors there); only the weak
// VisitExit(XMLDocument) 0x34ea84 and CompactMode 0x34ea9c thunks are
// bound here. Declaration-only below: emitting bodies here would
// duplicate the lib_batch8 symbols.

// ADDRESS: FIRMWAREEXE 0x0034ea9c
bool AlibabaCloud::OSS::tinyxml2::XMLPrinter::CompactMode(const XMLElement &element)
{
    (void)element;
    return _compactMode;
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
