#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>

// Consolidated tinyxml2 TU (upstream tinyxml2.cpp 6.2.0, vendored in
// aliyun-oss-cpp-sdk sdk/src/external/tinyxml2/): stock .symtab
// STT_FILE tinyxml2.cpp symbols are split across several reconstructed
// fragments by flag variant -- this file holds the exceptions-on
// non-PIC subset in VA order (0x34e018..0x34e95c; its 54 bound rows
// are -O0 -std=gnu++11 with no -fno-exceptions/-fPIC, rebrew test
// verified, e.g. StrPair ctor above prologue), class-grouped
// (StrPair, XMLVisitor, XMLUtil, XMLNode,
// XMLText, XMLComment, XMLDeclaration, XMLUnknown, XMLAttribute,
// XMLElement, XMLDocument): 55 ADDRESS anchors verified EXACT/RELOC
// by `rebrew test src/firmwareexe/tinyxml2.cpp --no-promote`.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0, overlay set;
// planner `consolidate --filter tinyxml2`: 355 matched, 147 movable,
// 68 sourceless LIBRARY, 4 cflags variants all -O0): no body can move
// in without copying it (rehome dry-run: this TU "does not define"
// each sibling symbol) while the sibling anchor stays, i.e. a
// duplicate VA definition + orphaned toml row.
// tinyxml2_extra.cpp / lib_batch7_tinyxml2.cpp share flags
// (-O0 -std=gnu++11 -fno-exceptions, bound rows verified RELOC/EXACT
// in place) but are separate TUs in this run's scope: their bodies
// interleaved in this VA range (tinyxml2_extra XMLElement tail
// 0x34e730..0x34e8b0; lib_batch7 MemPool dtor 0x34e110,
// XMLUtil::SkipWhiteSpace(char*) 0x34e280, XMLVisitor D0 0x34e15c,
// XMLText D0 0x34e5d8, XMLAttribute D0 0x34e710) stay put, since
// moving them requires rehome/rebind of rebrew-functions.toml
// (outside writable scope) and redefining the classes already
// declared here. lib_batch8_tinyxml2.cpp (MemPool ctor 0x34e0b0) and
// lib_batch9_oss_tinyxml2.cpp (XMLVisitor D1 0x34e130, XMLText
// ctor/dtor 0x34e570/0x34e5a4) are -O0 -fno-exceptions -fPIC, and the
// sourceless -fPIC rows (XMLAttribute ctor/dtor 0x34e688/0x34e6d0)
// disagree on flags/size with this non-PIC TU: never merge across
// the PIC/exceptions splits. Do not split this file per-class:
// XMLNode-derived classes share its layout helpers in this TU.
// VA 0x0034e23c (XMLUtil::SkipWhiteSpace(const char*)) has its body
// here and verifies RELOC 68/68B; its toml row is a sourceless
// match-lib LIBRARY row (-fPIC cflags), so rebrew counts 54 bound
// rows for 55 ADDRESS anchors here. Attribution check 2026-12-14:
// that row is kind=LIBRARY, note "tinyxml2 (aliyun-oss-cpp-sdk)",
// status RELOC 68B (no GAME/FUNCTION mis-tag); bound rows same note.
// Binding 0x0034e23c to this file needs a toml-lane promote/rebind
// (audit: `library bind-source` is C-only and rejects this C++
// symbol), never a hand edit.

namespace AlibabaCloud {
namespace OSS {
namespace tinyxml2 {

// MemPool/DynArray/MemPoolT layout-only declarations (canonical
// spelling as in tinyxml2_extra.cpp / upstream tinyxml2.h): no
// body/vtable is defined in this TU, so the 18-slot XMLNode and
// 2-slot XMLAttribute vtables are unaffected (sizeof unchanged).
// XMLNode/XMLAttribute _memPool below is MemPool* per upstream
// tinyxml2.h (aliyun-oss-cpp-sdk:965/1243) and tinyxml2_extra.cpp;
// spelling it void* here was a conflicting untyped-global spelling
// (same 4B slot, wrong pointee type). XMLDocument tail pools use
// MemPoolT<sizeof(T)> exactly as upstream tinyxml2.h:1897-1900,
// giving the stock pool sizes 60/40/56/52 proved below.
// Access specifiers mirror upstream: DynArray members are private
// there (lib_batch7/lib_batch8/lib_batch9 spell them private too;
// this TU spells them public only so the offset pins below can name
// them -- layout identical either way, no emission depends on it).
// MemPoolT::_root is Item* upstream (this TU already; lib_batch7's
// void* spelling is the same 4B slot).
class MemPool {
public:
    // Non-pure declared-only (upstream tinyxml2.h:334 `virtual
    // ~MemPool() {}`; body lives in lib_batch7_tinyxml2.cpp, stock
    // D1/D0 WEAK DEFAULT 52/30B @0x34e0dc/0x34e110). Spelling it
    // pure (=0) was wrong vs upstream and vs stock _ZTV...MemPoolE
    // @0x69e0f0 (36B .data.rel.ro: slots 0-1 NULL, 2-6
    // __cxa_pure_virtual): under project GCC 4.9.4 a pure dtor
    // emits __cxa_pure_virtual in slots 0-1, not the stock NULL
    // (verified by compiling this TU). ItemSize/Alloc/Free/
    // SetTracked/Clear staying pure keeps MemPool abstract.
    // No MemPool vtable/key function is emitted in this TU, so
    // anchored codegen is unchanged.
    virtual ~MemPool();
    virtual int ItemSize() const = 0;
    virtual void *Alloc() = 0;
    virtual void Free(void *) = 0;
    virtual void SetTracked() = 0;
    virtual void Clear() = 0;
};

template <class T, int INITIAL_SIZE>
class DynArray {
public:
    T *_mem;
    T _pool[INITIAL_SIZE];
    int _allocated;
    int _size;
};

template <int ITEM_SIZE>
class MemPoolT : public MemPool {
public:
    enum { ITEMS_PER_BLOCK = (4 * 1024) / ITEM_SIZE };
    union Item {
        Item *next;
        char itemData[ITEM_SIZE];
    };
    struct Block {
        Item items[ITEMS_PER_BLOCK];
    };
    virtual ~MemPoolT();
    virtual int ItemSize() const;
    virtual void *Alloc();
    virtual void Free(void *);
    virtual void SetTracked();
    virtual void Clear();

    // Ctor-proven internal layout pins (MemPoolT ctor @0x34ee58/0x34ef1c/
    // 0x34efe0/0x34f0a4: DynArray ctor this+4, zeroes +0x38/+0x3c/+0x40/
    // +0x44/+0x48; Alloc @0x34f684 uses _root +0x38, counters
    // +0x3c/+0x40/+0x44/+0x48). Nested struct can name the private
    // members without widening access (upstream private:); typedefs
    // only, emitted only when LayoutPins<N> is instantiated below.
    // ILP32-only: LP64 hosts widen pointers and shift offsets.
    struct LayoutPins {
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
        typedef char BlockPtrsPin[__builtin_offsetof(MemPoolT<ITEM_SIZE>, _blockPtrs) == 0x04 ? 1 : -1];
        typedef char RootPin[__builtin_offsetof(MemPoolT<ITEM_SIZE>, _root) == 0x38 ? 1 : -1];
        typedef char CurrentAllocsPin[__builtin_offsetof(MemPoolT<ITEM_SIZE>, _currentAllocs) == 0x3c ? 1 : -1];
        typedef char NAllocsPin[__builtin_offsetof(MemPoolT<ITEM_SIZE>, _nAllocs) == 0x40 ? 1 : -1];
        typedef char MaxAllocsPin[__builtin_offsetof(MemPoolT<ITEM_SIZE>, _maxAllocs) == 0x44 ? 1 : -1];
        typedef char NUntrackedPin[__builtin_offsetof(MemPoolT<ITEM_SIZE>, _nUntracked) == 0x48 ? 1 : -1];
        typedef char ItemNextPin[__builtin_offsetof(Item, next) == 0 ? 1 : -1];
        typedef char ItemDataPin[__builtin_offsetof(Item, itemData) == 0 ? 1 : -1];
        typedef char BlockItemsPin[__builtin_offsetof(Block, items) == 0 ? 1 : -1];
        typedef char ItemSizePin[sizeof(Item) == ITEM_SIZE ? 1 : -1];
        typedef char BlockSizePin[sizeof(Block) == ITEMS_PER_BLOCK * ITEM_SIZE ? 1 : -1];
#endif // ILP32
    };

private:
    DynArray<Block *, 10> _blockPtrs;
    Item *_root;
    int _currentAllocs;
    int _nAllocs;
    int _maxAllocs;
    int _nUntracked;
};

// Force the four stock MemPoolT instantiations' LayoutPins (sizeof/
// pool-stride pins below): a drift in any _root/counter offset or
// Item/Block size fails here even though the members stay private.
template struct MemPoolT<60>::LayoutPins;
template struct MemPoolT<40>::LayoutPins;
template struct MemPoolT<56>::LayoutPins;
template struct MemPoolT<52>::LayoutPins;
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

// Upstream tinyxml2 XMLError (must match XMLDocument::_errorNames[]
// 0x6a0ee0, 84B/.data: 21 entries incl. both UNUSED_* strings and
// XML_ELEMENT_DEPTH_EXCEEDED at index 20; tinyxml2_extra.cpp /
// lib_batch9_oss_tinyxml2.cpp spell it identically -- the earlier
// spelling here omitted UNUSED_XML_ERROR_ELEMENT_MISMATCH (index 6),
// UNUSED_XML_ERROR_IDENTIFYING_TAG (index 9) and
// XML_ELEMENT_DEPTH_EXCEEDED, shifting every later value by 1-3 vs
// ErrorIDToName's _errorNames[errorID] indexing. XMLDocument ctor
// 0x34cb2c stores it at +0x38.)
enum XMLError {
    XML_SUCCESS = 0,
    XML_NO_ATTRIBUTE,
    XML_WRONG_ATTRIBUTE_TYPE,
    XML_ERROR_FILE_NOT_FOUND,
    XML_ERROR_FILE_COULD_NOT_BE_OPENED,
    XML_ERROR_FILE_READ_ERROR,
    UNUSED_XML_ERROR_ELEMENT_MISMATCH,
    XML_ERROR_PARSING_ELEMENT,
    XML_ERROR_PARSING_ATTRIBUTE,
    UNUSED_XML_ERROR_IDENTIFYING_TAG,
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
    // Upstream tinyxml2.h (aliyun-oss-cpp-sdk vendored copy) public
    // flag enum; values evidenced by ParseText callers in sibling TUs
    // (NEEDS_NEWLINE_NORMALIZATION) and Set() OR-ing NEEDS_FLUSH
    // below. Kept in this TU's declaration so the flag constants share
    // one evidenced spelling with tinyxml2_extra.cpp/lib_batch9.
    enum {
        NEEDS_ENTITY_PROCESSING = 0x01,
        NEEDS_NEWLINE_NORMALIZATION = 0x02,
        NEEDS_WHITESPACE_COLLAPSING = 0x04,
        TEXT_ELEMENT = NEEDS_ENTITY_PROCESSING | NEEDS_NEWLINE_NORMALIZATION,
        TEXT_ELEMENT_LEAVE_ENTITIES = NEEDS_NEWLINE_NORMALIZATION,
        ATTRIBUTE_NAME = 0,
        ATTRIBUTE_VALUE = NEEDS_ENTITY_PROCESSING | NEEDS_NEWLINE_NORMALIZATION,
        ATTRIBUTE_VALUE_LEAVE_ENTITIES = NEEDS_NEWLINE_NORMALIZATION,
        COMMENT = NEEDS_NEWLINE_NORMALIZATION
    };

    int _flags;    // +0x00
    char *_start;  // +0x04
    char *_end;    // +0x08

    StrPair();
    void Reset();
    void Set(char *start, char *end, int flags);
    bool Empty() const;
    void SetInternedStr(const char *str);

private:
    // Upstream tinyxml2 6.2.0 (aliyun-oss-cpp-sdk vendored copy):
    // private enum, values evidenced by Set() OR-ing 0x100.
    enum {
        NEEDS_FLUSH = 0x100,
        NEEDS_DELETE = 0x200
    };
};

// Stock StrPair layout pin (tinyxml2_extra.cpp ASSERT_STATIC):
// sizeof(StrPair)==12 (int + 2 pointers on ARM32), offsets claimed
// on the members above. No polymorphic base here, so plain sizeof
// pins suffice (no invalid-offsetof diagnostic to silence).
// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char StrPairSizePin[sizeof(StrPair) == 12 ? 1 : -1];
typedef char StrPairFlagsPin[__builtin_offsetof(StrPair, _flags) == 0 ? 1 : -1];
typedef char StrPairStartPin[__builtin_offsetof(StrPair, _start) == 4 ? 1 : -1];
typedef char StrPairEndPin[__builtin_offsetof(StrPair, _end) == 8 ? 1 : -1];
#endif // ILP32

// ADDRESS: FIRMWAREEXE 0x0034e018
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPairC2Ev
AlibabaCloud::OSS::tinyxml2::StrPair::StrPair()
    : _flags(0), _start(0), _end(0)
{
}

// ADDRESS: FIRMWAREEXE 0x0034e040
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPair3SetEPcS3_i
void AlibabaCloud::OSS::tinyxml2::StrPair::Set(char *start, char *end, int flags)
{
    Reset();
    _start = start;
    _end = end;
    _flags = flags | NEEDS_FLUSH;
}

// ADDRESS: FIRMWAREEXE 0x0034e070
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27StrPair5EmptyEv
bool AlibabaCloud::OSS::tinyxml2::StrPair::Empty() const
{
    return _start == _end;
}

// ADDRESS: FIRMWAREEXE 0x0034e094
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPair14SetInternedStrEPKc
void AlibabaCloud::OSS::tinyxml2::StrPair::SetInternedStr(const char *str)
{
    Reset();
    _start = const_cast<char *>(str);
}

// Stock .symtab: XMLUtil/XMLVisitor/XMLNode/XMLText/XMLComment/
// XMLDeclaration/XMLUnknown/XMLAttribute/XMLElement/XMLDocument
// vtables, typeinfo and members are HIDDEN (e.g. _ZTV...XMLVisitorE
// 0x69c2d8 48B WEAK HIDDEN .data.rel.ro; _ZTV...XMLNodeE 0x69e040
// 80B GLOBAL HIDDEN); StrPair stays DEFAULT (WEAK DEFAULT funcs).
class __attribute__((visibility("hidden"))) XMLVisitor {
public:
    // Declared-only dtor: stock D1 (0x34e130, 44B -fPIC) / D0
    // (0x34e15c) bodies live in lib_batch9/lib_batch7, and the stock
    // vtable (_ZTV...XMLVisitorE 0x69c2d8, 48B WEAK HIDDEN
    // .data.rel.ro, slots D1/D0 + 8 Visit*) is emitted by that
    // -fPIC TU. An inline {} body here emitted weak 40B non-PIC
    // D1/D2 copies (size mismatch vs stock 44B) and a GLOBAL vtable
    // whose slots pointed at them; declared-only (cf. XMLAttribute
    // below, XMLNode pure dtor) makes both vtable and D1/D0
    // external references resolved to the stock -fPIC definitions.
    virtual ~XMLVisitor();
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
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor10VisitEnterERKNS1_11XMLDocumentE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::VisitEnter(const XMLDocument &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e194
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor9VisitExitERKNS1_11XMLDocumentE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::VisitExit(const XMLDocument &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1ac
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor10VisitEnterERKNS1_10XMLElementEPKNS1_12XMLAttributeE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::VisitEnter(const XMLElement &, const XMLAttribute *)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1c4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor9VisitExitERKNS1_10XMLElementE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::VisitExit(const XMLElement &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1dc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor5VisitERKNS1_14XMLDeclarationE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::Visit(const XMLDeclaration &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e1f4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor5VisitERKNS1_7XMLTextE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::Visit(const XMLText &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e20c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor5VisitERKNS1_10XMLCommentE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::Visit(const XMLComment &)
{
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034e224
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitor5VisitERKNS1_10XMLUnknownE
bool AlibabaCloud::OSS::tinyxml2::XMLVisitor::Visit(const XMLUnknown &)
{
    return true;
}

class __attribute__((visibility("hidden"))) XMLUtil {
public:
    static const char *SkipWhiteSpace(const char *p, int *curLineNumPtr);
    static bool IsWhiteSpace(char p);
    static bool IsNameStartChar(unsigned char ch);
    static bool IsNameChar(unsigned char ch);
    static bool StringEqual(const char *p, const char *q, int nChar);
    static bool IsUTF8Continuation(const char p);
};

// ADDRESS: FIRMWAREEXE 0x0034e23c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil14SkipWhiteSpaceEPKcPi
const char *AlibabaCloud::OSS::tinyxml2::XMLUtil::SkipWhiteSpace(const char *p, int *curLineNumPtr)
{
    while (IsWhiteSpace(*p)) {
        if (curLineNumPtr && *p == '\n') {
            *curLineNumPtr += 1;
        }
        ++p;
    }
    return p;
}

// ADDRESS: FIRMWAREEXE 0x0034e29c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil12IsWhiteSpaceEc
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::IsWhiteSpace(char p)
{
    return !IsUTF8Continuation(p) && isspace(static_cast<unsigned char>(p));
}

// ADDRESS: FIRMWAREEXE 0x0034e2d8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil15IsNameStartCharEh
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::IsNameStartChar(unsigned char ch)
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
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil10IsNameCharEh
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::IsNameChar(unsigned char ch)
{
    return IsNameStartChar(ch)
        || isdigit(ch)
        || ch == '.'
        || ch == '-';
}

// ADDRESS: FIRMWAREEXE 0x0034e358
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil11StringEqualEPKcS4_i
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::StringEqual(const char *p, const char *q, int nChar)
{
    if (p == q) {
        return true;
    }
    return strncmp(p, q, nChar) == 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e390
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil18IsUTF8ContinuationEc
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::IsUTF8Continuation(const char p)
{
    return (p & 0x80) != 0;
}

class __attribute__((visibility("hidden"))) XMLNode {
public:
    // Stock layout (ctor 0x34ac9c, _ZTVN...XMLNodeE 0x69e040 80B, 18 slots):
    // slots 0-11 To* (non-const then const), 12-14 pure ShallowClone/
    // ShallowEqual/Accept, 15-16 virtual dtor (NULL,NULL in abstract
    // base vtable per .data.rel.ro dump at 0x69e040+0x3c/0x40; GCC
    // emits NULL for a pure virtual dtor, not __cxa_pure_virtual;
    // derived D1/D0 in concrete vtables), 17 ParseDeep. The
    // dtor must be declared between Accept and ParseDeep: declaring it
    // first would shift every slot by 2. Members below keep identical
    // offsets/sizes (vptr +0x00 .. _memPool +0x30, total 0x34).

    XMLDocument *_document;  // +0x04
    XMLNode *_parent;        // +0x08
    mutable StrPair _value;  // +0x0c (12 bytes -> +0x18; upstream mutable)
    int _parseLineNum;       // +0x18
    XMLNode *_firstChild;    // +0x1c
    XMLNode *_lastChild;     // +0x20
    XMLNode *_prev;          // +0x24
    XMLNode *_next;          // +0x28
    void *_userData;         // +0x2c (upstream void*; ctor 0x34ac9c zeroes +0x04..+0x30 stepwise, no accessors in any TU)
    MemPool *_memPool;       // +0x30 (total 0x34; ctor zeroes it, CreateUnlinkedNode stores the pool here)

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
    virtual XMLNode *ShallowClone(XMLDocument *document) const = 0;
    virtual bool ShallowEqual(const XMLNode *compare) const = 0;
    virtual bool Accept(XMLVisitor *visitor) const = 0;
    // Non-pure declared-only (upstream tinyxml2.h:947 `virtual
    // ~XMLNode();`, defined tinyxml2.cpp:759; stock D1 GLOBAL
    // HIDDEN 80B @0x34ad00 / D0 30B @0x34ad50, -O0 -fPIC LIBRARY
    // rows): binary _ZTV...XMLNodeE 0x69e040 (80B .data.rel.ro)
    // slots 15-16 are NULL (0x69e07c/0x69e080), slots 12-14 are
    // __cxa_pure_virtual PLT 0x314dc, derived vtables put concrete
    // D1/D0 at 15-16. Spelling the dtor pure (=0) does NOT
    // reproduce the NULL slots under project GCC 4.9.4: it emits
    // __cxa_pure_virtual at slots 15-16 (verified by compiling
    // this TU and dumping .rel.rodata). Non-pure declared-only
    // instead emits no relocation at slots 15-16 (zero words ==
    // stock NULL, verified in .rel.rodata: only slots 12-14 keep
    // __cxa_pure_virtual; derived vtables unaffected) and matches
    // the upstream declaration; ShallowClone/ShallowEqual/Accept
    // staying pure keeps XMLNode abstract. No body defined here:
    // defining it would duplicate the bound sibling definition.
    virtual ~XMLNode();
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
    const XMLNode *Parent() const;
    const XMLNode *FirstChild() const;
    XMLNode *FirstChild();
    const XMLNode *NextSibling() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e3ac
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode11GetDocumentEv
XMLDocument *AlibabaCloud::OSS::tinyxml2::XMLNode::GetDocument()
{
    return _document;
}

// ADDRESS: FIRMWAREEXE 0x0034e3c4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode9ToElementEv
XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::ToElement()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e3d8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode6ToTextEv
XMLText *AlibabaCloud::OSS::tinyxml2::XMLNode::ToText()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e3ec
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode9ToCommentEv
XMLComment *AlibabaCloud::OSS::tinyxml2::XMLNode::ToComment()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e400
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode10ToDocumentEv
XMLDocument *AlibabaCloud::OSS::tinyxml2::XMLNode::ToDocument()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e414
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode13ToDeclarationEv
XMLDeclaration *AlibabaCloud::OSS::tinyxml2::XMLNode::ToDeclaration()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e428
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode9ToUnknownEv
XMLUnknown *AlibabaCloud::OSS::tinyxml2::XMLNode::ToUnknown()
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e43c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode9ToElementEv
const XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::ToElement() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e450
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode6ToTextEv
const XMLText *AlibabaCloud::OSS::tinyxml2::XMLNode::ToText() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e464
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode9ToCommentEv
const XMLComment *AlibabaCloud::OSS::tinyxml2::XMLNode::ToComment() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e478
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode10ToDocumentEv
const XMLDocument *AlibabaCloud::OSS::tinyxml2::XMLNode::ToDocument() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e48c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode13ToDeclarationEv
const XMLDeclaration *AlibabaCloud::OSS::tinyxml2::XMLNode::ToDeclaration() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e4a0
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode9ToUnknownEv
const XMLUnknown *AlibabaCloud::OSS::tinyxml2::XMLNode::ToUnknown() const
{
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034e4b4
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode6ParentEv
const XMLNode *AlibabaCloud::OSS::tinyxml2::XMLNode::Parent() const
{
    return _parent;
}

// ADDRESS: FIRMWAREEXE 0x0034e4cc
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode10FirstChildEv
const XMLNode *AlibabaCloud::OSS::tinyxml2::XMLNode::FirstChild() const
{
    return _firstChild;
}

// ADDRESS: FIRMWAREEXE 0x0034e4e4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode10FirstChildEv
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLNode::FirstChild()
{
    return _firstChild;
}

// ADDRESS: FIRMWAREEXE 0x0034e4fc
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode11NextSiblingEv
const XMLNode *AlibabaCloud::OSS::tinyxml2::XMLNode::NextSibling() const
{
    return _next;
}

class __attribute__((visibility("hidden"))) XMLText : public XMLNode {
public:
    bool _isCData; // +0x34

    virtual XMLText *ToText();
    virtual const XMLText *ToText() const;
    // Declared-only stock vtable slots 12-17 (0x69c238, 80B:
    // ShallowClone/ShallowEqual/Accept, D1/D0, ParseDeep); bodies
    // live in sibling TUs. Without these the emitted vtable put
    // __cxa_pure_virtual in slots 12-16 and XMLNode::ParseDeep in
    // slot 17. XMLText D1/D2 share one stock address (D2 name).
    virtual ~XMLText();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
    void SetCData(bool isCData);
    bool CData() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e514
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLText6ToTextEv
XMLText *AlibabaCloud::OSS::tinyxml2::XMLText::ToText()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e528
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLText6ToTextEv
const XMLText *AlibabaCloud::OSS::tinyxml2::XMLText::ToText() const
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e53c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLText8SetCDataEb
void AlibabaCloud::OSS::tinyxml2::XMLText::SetCData(bool isCData)
{
    _isCData = isCData;
}

// ADDRESS: FIRMWAREEXE 0x0034e558
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLText5CDataEv
bool AlibabaCloud::OSS::tinyxml2::XMLText::CData() const
{
    return _isCData;
}

class __attribute__((visibility("hidden"))) XMLComment : public XMLNode {
public:
    virtual XMLComment *ToComment();
    virtual const XMLComment *ToComment() const;
    // Declared-only stock vtable slots 12-17 (0x69c1e8, 80B);
    // bodies in sibling TUs. Cf. XMLText note above.
    virtual ~XMLComment();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

// ADDRESS: FIRMWAREEXE 0x0034e5f8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLComment9ToCommentEv
XMLComment *AlibabaCloud::OSS::tinyxml2::XMLComment::ToComment()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e60c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLComment9ToCommentEv
const XMLComment *AlibabaCloud::OSS::tinyxml2::XMLComment::ToComment() const
{
    return this;
}

class __attribute__((visibility("hidden"))) XMLDeclaration : public XMLNode {
public:
    virtual XMLDeclaration *ToDeclaration();
    virtual const XMLDeclaration *ToDeclaration() const;
    // Declared-only stock vtable slots 12-17 (0x69c198, 80B);
    // bodies in sibling TUs. Cf. XMLText note above.
    virtual ~XMLDeclaration();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

// ADDRESS: FIRMWAREEXE 0x0034e620
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml214XMLDeclaration13ToDeclarationEv
XMLDeclaration *AlibabaCloud::OSS::tinyxml2::XMLDeclaration::ToDeclaration()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e634
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml214XMLDeclaration13ToDeclarationEv
const XMLDeclaration *AlibabaCloud::OSS::tinyxml2::XMLDeclaration::ToDeclaration() const
{
    return this;
}

class __attribute__((visibility("hidden"))) XMLUnknown : public XMLNode {
public:
    virtual XMLUnknown *ToUnknown();
    virtual const XMLUnknown *ToUnknown() const;
    // Declared-only stock vtable slots 12-17 (0x69c148, 80B);
    // bodies in sibling TUs. Cf. XMLText note above.
    virtual ~XMLUnknown();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

// ADDRESS: FIRMWAREEXE 0x0034e648
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLUnknown9ToUnknownEv
XMLUnknown *AlibabaCloud::OSS::tinyxml2::XMLUnknown::ToUnknown()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e65c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLUnknown9ToUnknownEv
const XMLUnknown *AlibabaCloud::OSS::tinyxml2::XMLUnknown::ToUnknown() const
{
    return this;
}

class __attribute__((visibility("hidden"))) XMLAttribute {
public:
    // Stock ctor 0x34e688: vptr +0x00, StrPair ctors at +0x04/+0x10,
    // _parseLineNum +0x1c, _next +0x20, _memPool +0x24. Virtual dtor
    // declares the vtable slot (vtable 0x69c2c8: D1/D0 only); D0 body
    // (0x34e710) lives in lib_batch7_tinyxml2.cpp (-fno-exceptions).
    // Ctor (0x34e688) / D1+D2 (0x34e6d0) bodies stay sourceless -fPIC
    // match-lib rows (72/64B, vtable via _ZTV+8 add-pc): this TU is
    // non-PIC (80/72B), so a body here mismatches on size.
    virtual ~XMLAttribute();
    mutable StrPair _name;   // +0x04 (12 bytes; upstream mutable)
    mutable StrPair _value;  // +0x10 (12 bytes; upstream mutable)
    int _parseLineNum;       // +0x1c
    XMLAttribute *_next;     // +0x20
    MemPool *_memPool;       // +0x24

    const XMLAttribute *Next() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e670
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute4NextEv
const XMLAttribute *AlibabaCloud::OSS::tinyxml2::XMLAttribute::Next() const
{
    return _next;
}

class __attribute__((visibility("hidden"))) XMLElement : public XMLNode {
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
    // Declared-only stock vtable slots 12-17 (0x69c0f8, 80B);
    // bodies in sibling TUs. Cf. XMLText note above.
    virtual ~XMLElement();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
    const XMLAttribute *FirstAttribute() const;
    ElementClosingType ClosingType() const;
};

// ADDRESS: FIRMWAREEXE 0x0034e750
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement9ToElementEv
XMLElement *AlibabaCloud::OSS::tinyxml2::XMLElement::ToElement()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e764
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement9ToElementEv
const XMLElement *AlibabaCloud::OSS::tinyxml2::XMLElement::ToElement() const
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e8d4
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement14FirstAttributeEv
const XMLAttribute *AlibabaCloud::OSS::tinyxml2::XMLElement::FirstAttribute() const
{
    return _rootAttribute;
}

// ADDRESS: FIRMWAREEXE 0x0034e8ec
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement11ClosingTypeEv
XMLElement::ElementClosingType AlibabaCloud::OSS::tinyxml2::XMLElement::ClosingType() const
{
    return _closingType;
}

class __attribute__((visibility("hidden"))) XMLDocument : public XMLNode {
public:
    bool _writeBOM;              // +0x34
    bool _processEntities;       // +0x35
    // +0x36..0x37 alignment hole before _errorID (+0x38 per ctor
    // 0x34cb2c), same canonical layout as lib_batch7_tinyxml2.cpp /
    // tinyxml2_extra.cpp XMLDocument (natural enum alignment).
    XMLError _errorID;           // +0x38 (ctor 0x34cb2c str [r3,#0x38])
    Whitespace _whitespaceMode;  // +0x3c
    // Tail beyond _whitespaceMode proven by ctor 0x34cb2c stores
    // (strb +0x34/+0x35, str +0x38/+0x3c, StrPair ctor at this+0x40,
    // str +0x4c/+0x50/+0x54/+0x58, DynArray ctor at this+0x5c,
    // MemPoolT<60/40/56/52> ctors at this+0x90/+0xdc/+0x128/+0x174):
    // mutable StrPair _errorStr at +0x40 (mutable so const ErrorStr()
    // can call non-const GetStr, as in tinyxml2_extra.cpp), then
    // _errorLineNum +0x4c, _charBuffer +0x50, _parseCurLineNum
    // +0x54, _parsingDepth +0x58. Pool users: NewElement 0x34cd9c
    // passes this+0x90 to CreateUnlinkedNode<XMLElement,60>,
    // CreateAttribute 0x34c8a8 Alloc()s this+0xdc (MemPoolT<40>),
    // NewText 0x34cdf8 passes this+0x128 to
    // CreateUnlinkedNode<XMLText,56>, and this+0x174 (MemPoolT<52>)
    // is shared by NewComment 0x34cdc8, NewDeclaration 0x34ce28 and
    // NewUnknown 0x34ce68 (all three 52B types, all pass +0x174) --
    // hence _nodePool52, not _commentPool: the earlier name implied
    // a per-type pool the binary contradicts. Names _elementPool/
    // _attributePool/_textPool follow upstream tinyxml2.h:1897-1900
    // (MemPoolT<sizeof(T)>); sizeof(XMLElement)==60 /
    // sizeof(XMLAttribute)==40 / sizeof(XMLText)==56 reproduce the
    // stock template arguments. tinyxml2_extra.cpp's _nodePool
    // (+0x90) / _elementPool (+0x128) / _textPool (+0x174) are shifted
    // aliases for the same slots. No method in this TU accesses the
    // tail, so anchored codegen is unchanged.
    mutable StrPair _errorStr;  // +0x40 (12B)
    int _errorLineNum;          // +0x4c
    char *_charBuffer;          // +0x50
    int _parseCurLineNum;       // +0x54
    int _parsingDepth;          // +0x58
    DynArray<XMLNode *, 10> _unlinked;                 // +0x5c (52B)
    MemPoolT<sizeof(XMLElement)> _elementPool;         // +0x90 MemPoolT<60>
    MemPoolT<sizeof(XMLAttribute)> _attributePool;     // +0xdc MemPoolT<40>
    MemPoolT<sizeof(XMLText)> _textPool;               // +0x128 MemPoolT<56>
    MemPoolT<sizeof(XMLComment)> _nodePool52;          // +0x174 MemPoolT<52> (Comment/Declaration/Unknown)

    virtual XMLDocument *ToDocument();
    virtual const XMLDocument *ToDocument() const;
    // Declared-only stock vtable slots 12-16 (0x69c0a8, 80B:
    // ShallowClone/ShallowEqual/Accept, D1/D0); bodies in sibling
    // TUs. No ParseDeep override: stock slot 17 is
    // XMLNode::ParseDeep. Cf. XMLText note above.
    virtual ~XMLDocument();
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    bool ProcessEntities() const;
    Whitespace WhitespaceMode() const;
    bool HasBOM() const;
};

// Stock layout pins (ARM32, cf. StrPairSizePin above): ctor-proven
// sizes/offsets in the comment above must compile, not merely read
// true -- a drift here fails the build instead of silently changing
// MemPoolT<sizeof(T)> pool stride or sizeof(XMLDocument). Typedefs
// only: no object emitted, anchored codegen unchanged. Offset pins
// use __builtin_offsetof (cf. include/classes/NetworkWifi.h: __GNUC__
// diagnostic push around the invalid-offsetof warning for
// polymorphic classes); they pin every ctor-proven offset claimed
// above, not just sizeof, so a member reorder that preserves size
// still fails here. StrPair offsets are pinned beside its size pin
// above; DynArray/MemPoolT internal offsets are pinned here because
// those layouts decide the XMLDocument pool strides at +0x90/+0xdc/
// +0x128/+0x174.
// ILP32-only: LP64 hosts widen pointers and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
// vptr-only abstract bases: MemPool (_ZTV 0x69e0f0 36B, D1/D0 NULL +
// 5 pure slots, classes-rtti.json) and XMLVisitor (_ZTV 0x69c2d8 48B:
// D1/D0 + 8 Visit*) carry no data members, so sizeof==4 (vptr, ARM32).
typedef char MemPoolSizePin[sizeof(MemPool) == 4 ? 1 : -1];
typedef char XMLVisitorSizePin[sizeof(XMLVisitor) == 4 ? 1 : -1];
typedef char XMLNodeSizePin[sizeof(XMLNode) == 52 ? 1 : -1];
typedef char XMLNodeDocumentPin[__builtin_offsetof(XMLNode, _document) == 0x04 ? 1 : -1];
typedef char XMLNodeParentPin[__builtin_offsetof(XMLNode, _parent) == 0x08 ? 1 : -1];
typedef char XMLNodeValuePin[__builtin_offsetof(XMLNode, _value) == 0x0c ? 1 : -1];
typedef char XMLNodeParseLineNumPin[__builtin_offsetof(XMLNode, _parseLineNum) == 0x18 ? 1 : -1];
typedef char XMLNodeFirstChildPin[__builtin_offsetof(XMLNode, _firstChild) == 0x1c ? 1 : -1];
typedef char XMLNodeLastChildPin[__builtin_offsetof(XMLNode, _lastChild) == 0x20 ? 1 : -1];
typedef char XMLNodePrevPin[__builtin_offsetof(XMLNode, _prev) == 0x24 ? 1 : -1];
typedef char XMLNodeNextPin[__builtin_offsetof(XMLNode, _next) == 0x28 ? 1 : -1];
typedef char XMLNodeUserDataPin[__builtin_offsetof(XMLNode, _userData) == 0x2c ? 1 : -1];
typedef char XMLNodeMemPoolPin[__builtin_offsetof(XMLNode, _memPool) == 0x30 ? 1 : -1];
typedef char XMLTextSizePin[sizeof(XMLText) == 56 ? 1 : -1];
typedef char XMLTextIsCDataPin[__builtin_offsetof(XMLText, _isCData) == 0x34 ? 1 : -1];
typedef char XMLCommentSizePin[sizeof(XMLComment) == 52 ? 1 : -1];
typedef char XMLDeclarationSizePin[sizeof(XMLDeclaration) == 52 ? 1 : -1];
typedef char XMLUnknownSizePin[sizeof(XMLUnknown) == 52 ? 1 : -1];
typedef char XMLAttributeSizePin[sizeof(XMLAttribute) == 40 ? 1 : -1];
typedef char XMLAttributeNamePin[__builtin_offsetof(XMLAttribute, _name) == 0x04 ? 1 : -1];
typedef char XMLAttributeValuePin[__builtin_offsetof(XMLAttribute, _value) == 0x10 ? 1 : -1];
typedef char XMLAttributeParseLineNumPin[__builtin_offsetof(XMLAttribute, _parseLineNum) == 0x1c ? 1 : -1];
typedef char XMLAttributeNextPin[__builtin_offsetof(XMLAttribute, _next) == 0x20 ? 1 : -1];
typedef char XMLAttributeMemPoolPin[__builtin_offsetof(XMLAttribute, _memPool) == 0x24 ? 1 : -1];
typedef char XMLElementSizePin[sizeof(XMLElement) == 60 ? 1 : -1];
typedef char XMLElementClosingTypePin[__builtin_offsetof(XMLElement, _closingType) == 0x34 ? 1 : -1];
typedef char XMLElementRootAttributePin[__builtin_offsetof(XMLElement, _rootAttribute) == 0x38 ? 1 : -1];
typedef char XMLDocumentSizePin[sizeof(XMLDocument) == 448 ? 1 : -1];
typedef char XMLDocumentWriteBOMPin[__builtin_offsetof(XMLDocument, _writeBOM) == 0x34 ? 1 : -1];
typedef char XMLDocumentProcessEntitiesPin[__builtin_offsetof(XMLDocument, _processEntities) == 0x35 ? 1 : -1];
typedef char XMLDocumentErrorIDPin[__builtin_offsetof(XMLDocument, _errorID) == 0x38 ? 1 : -1];
typedef char XMLDocumentWhitespaceModePin[__builtin_offsetof(XMLDocument, _whitespaceMode) == 0x3c ? 1 : -1];
typedef char XMLDocumentErrorStrPin[__builtin_offsetof(XMLDocument, _errorStr) == 0x40 ? 1 : -1];
typedef char XMLDocumentErrorLineNumPin[__builtin_offsetof(XMLDocument, _errorLineNum) == 0x4c ? 1 : -1];
typedef char XMLDocumentCharBufferPin[__builtin_offsetof(XMLDocument, _charBuffer) == 0x50 ? 1 : -1];
typedef char XMLDocumentParseCurLineNumPin[__builtin_offsetof(XMLDocument, _parseCurLineNum) == 0x54 ? 1 : -1];
typedef char XMLDocumentParsingDepthPin[__builtin_offsetof(XMLDocument, _parsingDepth) == 0x58 ? 1 : -1];
typedef char XMLDocumentUnlinkedPin[__builtin_offsetof(XMLDocument, _unlinked) == 0x5c ? 1 : -1];
typedef char XMLDocumentElementPoolPin[__builtin_offsetof(XMLDocument, _elementPool) == 0x90 ? 1 : -1];
typedef char XMLDocumentAttributePoolPin[__builtin_offsetof(XMLDocument, _attributePool) == 0xdc ? 1 : -1];
typedef char XMLDocumentTextPoolPin[__builtin_offsetof(XMLDocument, _textPool) == 0x128 ? 1 : -1];
typedef char XMLDocumentCommentPoolPin[__builtin_offsetof(XMLDocument, _nodePool52) == 0x174 ? 1 : -1];
typedef char MemPoolTSizePin[sizeof(MemPoolT<60>) == 76 ? 1 : -1];
typedef char MemPoolT40SizePin[sizeof(MemPoolT<40>) == 76 ? 1 : -1];
typedef char MemPoolT56SizePin[sizeof(MemPoolT<56>) == 76 ? 1 : -1];
typedef char MemPoolT52SizePin[sizeof(MemPoolT<52>) == 76 ? 1 : -1];
// MemPoolT internal members stay private (upstream tinyxml2.h
// private: _blockPtrs/_root/_currentAllocs/_nAllocs/_maxAllocs/
// _nUntracked); their offsets are pinned directly by the nested
// MemPoolT<N>::LayoutPins instantiations above (private access via
// the nested struct, no widening), on top of the four
// sizeof(MemPoolT<N>)==76 pins above and the four XMLDocument pool
// offsets (+0x90/+0xdc/+0x128/+0x174, stride 76). Binary proof for
// the shared tail: every MemPoolT<N> ctor (60 @0x34ee58, 40
// @0x34ef1c, 56 @0x34efe0, 52 @0x34f0a4) calls
// DynArray<Block*,10> ctor at this+4 then zeroes +0x38 (_root),
// +0x3c (_currentAllocs), +0x40 (_nAllocs), +0x44 (_maxAllocs),
// +0x48 (_nUntracked); MemPoolT<60>::Alloc @0x34f684 loads/stores
// _root at +0x38 and the counters at +0x3c/+0x40/+0x44/+0x48
// identically.
typedef char DynArraySizePin[sizeof(DynArray<XMLNode *, 10>) == 52 ? 1 : -1];
typedef char DynArrayMemPin[__builtin_offsetof(DynArray<XMLNode *, 10>, _mem) == 0 ? 1 : -1];
typedef char DynArrayPoolPin[__builtin_offsetof(DynArray<XMLNode *, 10>, _pool) == 4 ? 1 : -1];
typedef char DynArrayAllocatedPin[__builtin_offsetof(DynArray<XMLNode *, 10>, _allocated) == 44 ? 1 : -1];
typedef char DynArraySizeFieldPin[__builtin_offsetof(DynArray<XMLNode *, 10>, _size) == 48 ? 1 : -1];
// Same DynArray layout for the MemPoolT block-pointer arrays
// (ctor @0x34f780 for <60>: _mem=this+4, _allocated=10 at +44,
// _size=0 at +48; identical shape in the 40/56/52 instantiations).
typedef char DynBlockArraySizePin[sizeof(DynArray<MemPoolT<60>::Block *, 10>) == 52 ? 1 : -1];
typedef char DynBlockArrayMemPin[__builtin_offsetof(DynArray<MemPoolT<60>::Block *, 10>, _mem) == 0 ? 1 : -1];
typedef char DynBlockArrayPoolPin[__builtin_offsetof(DynArray<MemPoolT<60>::Block *, 10>, _pool) == 4 ? 1 : -1];
typedef char DynBlockArrayAllocatedPin[__builtin_offsetof(DynArray<MemPoolT<60>::Block *, 10>, _allocated) == 44 ? 1 : -1];
typedef char DynBlockArraySizeFieldPin[__builtin_offsetof(DynArray<MemPoolT<60>::Block *, 10>, _size) == 48 ? 1 : -1];
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#endif // ILP32

// ADDRESS: FIRMWAREEXE 0x0034e904
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml211XMLDocument10ToDocumentEv
XMLDocument *AlibabaCloud::OSS::tinyxml2::XMLDocument::ToDocument()
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e918
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml211XMLDocument10ToDocumentEv
const XMLDocument *AlibabaCloud::OSS::tinyxml2::XMLDocument::ToDocument() const
{
    return this;
}

// ADDRESS: FIRMWAREEXE 0x0034e92c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml211XMLDocument15ProcessEntitiesEv
bool AlibabaCloud::OSS::tinyxml2::XMLDocument::ProcessEntities() const
{
    return _processEntities;
}

// ADDRESS: FIRMWAREEXE 0x0034e944
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml211XMLDocument14WhitespaceModeEv
Whitespace AlibabaCloud::OSS::tinyxml2::XMLDocument::WhitespaceMode() const
{
    return _whitespaceMode;
}

// ADDRESS: FIRMWAREEXE 0x0034e95c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml211XMLDocument6HasBOMEv
bool AlibabaCloud::OSS::tinyxml2::XMLDocument::HasBOM() const
{
    return _writeBOM;
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
