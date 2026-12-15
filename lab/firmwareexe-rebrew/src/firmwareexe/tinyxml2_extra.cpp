#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <new>

// Consolidated tinyxml2 TU (single original -O0 -std=gnu++11 -fno-exceptions
// unit STT_FILE tinyxml2.cpp, 0x0034e018..0x0034e95c; do not merge -O2 Qt or
// ffsdk TUs): 87 anchored methods in strict firmwareExe VA order
// (0x00315a30..0x0034e8b0), exactly as in the original tinyxml2.cpp source
// layout, so each owning class forms one contiguous run except: the two
// 0x00315a30/0x00315a4c weak copies (XMLNode::FirstChildElement,
// XMLElement::Name) that also appear in the OssClientImpl TU, and the
// XMLElement tail at 0x0034e730..0x0034e8b0 (SetName/Query*Attribute/
// SetAttribute) which follows XMLDocument in VA order -- it is the same
// class-owned block split only by strict VA order, banners below say so
// at both sites. 64 rows bound
// in rebrew-functions.toml to this file (non-PIC, -O0 -std=gnu++11
// -fno-exceptions) + 23 SYMBOL-anchored match-lib twins recorded sourceless
// in rebrew-functions.toml under the upstream -fPIC flags (-O0 -fPIC
// -fno-exceptions, updated_by="match"); both spellings byte-match
// (EXACT/RELOC) under this TU's non-PIC compile, so the twins are proven
// duplicates, not missing bindings. No VA changed. _errorNames stays
// immediately before ErrorIDToName. Re-verified 2026-12-14 (rebrew
// 6.154.0): `library bind-source` refuses .cpp/C++ symbols and
// `source binding rebind` refuses this TU, so the 23 sourceless
// twins stay sourceless LIBRARY rows (still counted by `rebrew
// status`); no binding repair is available without C++ bind-source.
// Consolidation note: already one
// class-owned TU in strict VA order (per-class banners below);
// splitting per class would need `rebrew source rehome` per VA to
// new destinations (toml not in writable scope) and would break the
// documented weak-copy sharing at 0x00315a30/0x00315a4c, so no split.
// Live recheck 2026-12-14 (rebrew 6.154.0): bind-source still
// errors "bind-source requires a supported C symbol and .c
// source"; rebind still errors "replacement is outside the
// target/shared source discovery roots"; 87 anchors strictly
// VA-ordered 0x00315a30..0x0034e8b0. No body move.
// Merge recheck 2026-12-14 (both tinyxml TUs in lane scope):
// lib_batch9_oss_tinyxml2.cpp is the same STT_FILE tinyxml2.cpp
// (36 disjoint anchors, 0x00349fa4..0x0034f1dc) but bound -O0 -fPIC
// vs this TU's non-PIC -O0; lib9 StrPair::Reset under non-PIC flags
// is SIZE_MISMATCH 62/76B and rehome/rebind dry-runs fail (see lib9
// header), so no merge until stubs+flags unify via toml lane.
// match-lib recheck 2026-12-14 (rebrew 6.154.0, --dry-run --source-dir
// this TU at -O0 -std=gnu++11 -fno-exceptions): 84 matched (7 EXACT +
// 77 RELOC, 5050B); every match already LIBRARY-bound (counted across
// the 64 file-bound rows + 23 sourceless -fPIC twins above, not a
// per-match partition). The probe does not return 3 anchored bodies
// (SetBoolSerialization 0x0034a43c, ErrorIDToName 0x0034d348,
// ErrorStr 0x0034d36c) -- all three are sourceless LIBRARY rows and
// pass `rebrew test` as RELOC, but at <100% similarity their
// reloc-normalized bodies do not survive match-lib symbol matching;
// they are not missing bindings. `rebrew test` verdicts 87 anchored
// bodies: 7 EXACT + 80 RELOC -- no new row to record, LIBRARY
// attribution confirmed, no FUNCTION mis-tag. Probe only.
// LIBRARY audit 2026-12-15 (lane-9, rebrew 6.154.0, --dry-run):
// reproduced 84 (7 EXACT + 77 RELOC, 5050B), all LIBRARY-bound;
// per-file test (--no-promote) still 7 EXACT + 80 RELOC.
// Consolidation recheck 2026-12-15 (lane-9, rebrew 6.154.0):
// planner tinyxml2.cpp->tinyxml2.cpp 355 matched/147 movable/
// 140 home/68 sourceless LIBRARY, all -O0, 0 conflicts, 0 dups;
// 85 bound here + 55 canonical tinyxml2.cpp. This TU already one
// class-owned TU in strict VA order (per-class banners; XMLNode/
// XMLElement weak copies 0x315a30/0x315a4c + XMLElement tail
// 0x34e730.. in VA order) at -O0 -fno-exceptions non-PIC.
// Merging lib_batch7/8/9 + canonical needs rehome-per-VA across
// PIC/exceptions splits (toml + siblings outside writable scope);
// never merge -O0 PIC/non-PIC across flags. 87 anchors VA-ordered
// 0x315a30..0x34e8b0, 7 EXACT + 80 RELOC, zero inline asm. No move.
// Consolidation recheck 2026-12-15 (lane-9b, rebrew 6.154.0):
// live self-rehome probe 0x315a30 still errors "does not define
// ...XMLNode::FirstChildElement"; lib_batch7/8/9 -fPIC siblings
// + toml outside writable scope, PIC/non-PIC must not merge.
// Already one class-owned tinyxml2.cpp TU in strict VA order
// (split runs are VA-ordered weak copies + XMLElement tail,
// bannered above); 87 anchors, 7 EXACT + 80 RELOC. No move.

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

// Stock XMLDocument ctor symbol _ZN12AlibabaCloud3OSS8tinyxml2
// 11XMLDocumentC1EbNS1_10WhitespaceE (0x0034cb2c) and WhitespaceMode()
// _ZNK...11XMLDocument14WhitespaceModeEv prove the scoped enum type
// (canonical tinyxml2.cpp likewise); stored as a plain int at +0x3c.
enum Whitespace {
    PRESERVE_WHITESPACE,
    COLLAPSE_WHITESPACE
};

class StrPair {
public:
    int _flags;    // +0x00
    char *_start;  // +0x04
    char *_end;    // +0x08

    ~StrPair();
    void Reset();
    void TransferTo(StrPair *pair);
    void Set(char *start, char *end, int flags);
    void SetStr(const char *str, int flags = 0);
    void SetInternedStr(const char *str);
    const char *GetStr();
    bool Empty() const;
    char *ParseText(char *p, const char *endTag, int flags, int *curLineNum);
    char *ParseName(char *p);
    void CollapseWhitespace();

private:
    enum {
        NEEDS_FLUSH = 0x100,
        NEEDS_DELETE = 0x200
    };
};

// Stock StrPair layout pin (tinyxml2.cpp ASSERT_STATIC):
// sizeof(StrPair)==12; preserved from the original 79-method TU.
typedef char StrPairSizePin[sizeof(StrPair) == 12 ? 1 : -1];

class MemPool {
public:
    // Stock _ZTVN12AlibabaCloud3OSS8tinyxml27MemPoolE (0x0069e0f0, 36B,
    // .data.rel.ro): D1/D0 NULL, ItemSize/Alloc/Free/SetTracked/Clear
    // all __cxa_pure_virtual; no _ZN...7MemPool4FreeEPv symbol exists
    // (only MemPoolT<N>::Free). Free must be pure like the other slots,
    // and so must the dtor: stock D slots are NULL (pure), while a
    // non-pure decl here emits D1/D0 entries if this TU ever emits
    // the vtable. Stock ~MemPool D1/D0 are WEAK FUNC (defined in
    // lib_batch7_tinyxml2.cpp, pure dtor defined out of line).
    virtual ~MemPool() = 0;
    virtual int ItemSize() const = 0;
    virtual void *Alloc() = 0;
    virtual void Free(void *) = 0;
    virtual void SetTracked() = 0;
    virtual void Clear() = 0;
};

template <class T, int INITIAL_SIZE>
class DynArray {
public:
    int Size() const;
    T &operator[](int i);
    void Push(T item);
    void SwapRemove(int index);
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

private:
    DynArray<Block *, 10> _blockPtrs;
    Item *_root;
    int _currentAllocs;
    int _nAllocs;
    int _maxAllocs;
    int _nUntracked;
};

class __attribute__((visibility("hidden"))) XMLUtil {
public:
    static bool StringEqual(const char *p, const char *q, int nChar = 0x7fffffff);
    static void ToStr(int v, char *buffer, int bufferSize);
    static void ToStr(unsigned v, char *buffer, int bufferSize);
    static void ToStr(bool v, char *buffer, int bufferSize);
    static void ToStr(float v, char *buffer, int bufferSize);
    static void ToStr(double v, char *buffer, int bufferSize);
    static void ToStr(int64_t v, char *buffer, int bufferSize);

    static bool ToInt(const char *str, int *value);
    static bool ToUnsigned(const char *str, unsigned *value);
    static bool ToBool(const char *str, bool *value);
    static bool ToFloat(const char *str, float *value);
    static bool ToDouble(const char *str, double *value);
    static bool ToInt64(const char *str, int64_t *value);
    static void SetBoolSerialization(const char *pTrue, const char *pFalse);
    static const char *ReadBOM(const char *p, bool *bom);
    static void ConvertUTF32ToUTF8(unsigned long input, char *buffer, int *len);
    static const char *GetCharacterRef(const char *p, char *buffer, int *len);
    static const char *SkipWhiteSpace(const char *p, int *curLineNumPtr);
    static char *SkipWhiteSpace(char *p, int *curLineNumPtr);
    static bool IsWhiteSpace(char p);
    static bool IsNameStartChar(unsigned char ch);
    static bool IsNameChar(unsigned char ch);
    static bool IsUTF8Continuation(char p);
    static const char *writeBoolTrue;
    static const char *writeBoolFalse;
};

class __attribute__((visibility("hidden"))) XMLVisitor {
public:
    // Non-inline dtor decl-only here (canonical tinyxml2.cpp /
    // lib_batch9_oss_tinyxml2.cpp spelling): stock _ZTV...XMLVisitorE
    // 48B .data.rel.ro (2-word header + D1/D0 + 8 Visit* slots);
    // inline empty body here emitted a weak vtable with inline D1/D0
    // instead of referencing external WEAK D1 @0x34e131/D0 @0x34e15d.
    // No XMLVisitor body anchored in this TU, so codegen unchanged.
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

class __attribute__((visibility("hidden"))) XMLNode {
public:
    // Stock _ZTVN12AlibabaCloud3OSS8tinyxml27XMLNodeE (0x0069e040, 80B,
    // .data.rel.ro): slots 0-11 To* (non-const then const), 12-14
    // __cxa_pure_virtual ShallowClone/ShallowEqual/Accept, 15-16 NULL
    // (__cxa_pure_virtual) in abstract base, 17 ParseDeep(symbol 0x0034b159).
    // Dtor must sit between Accept and ParseDeep and be pure (=0, cf.
    // canonical tinyxml2.cpp): a non-pure dtor emits weak D1/D0 entries
    // in this abstract base vtable instead of NULL,NULL, and declaring
    // it first or omitting it yields 68B derived vtables whose slot 15
    // dispatches to Accept, not D1 (stock derived vtables are 80B).
    XMLDocument *_document;  // +0x04
    XMLNode *_parent;        // +0x08
    mutable StrPair _value;  // +0x0c (12 bytes -> ends at 0x18)
    int _parseLineNum;       // +0x18
    XMLNode *_firstChild;    // +0x1c
    XMLNode *_lastChild;     // +0x20
    XMLNode *_prev;          // +0x24
    XMLNode *_next;          // +0x28
    void *_userData;         // +0x2c
    MemPool *_memPool;       // +0x30 (ctor 0x34ac9c zeroes it; pools store MemPoolT<N>* here)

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
    virtual ~XMLNode() = 0;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);

    const char *Value() const;
    void SetValue(const char *val, bool staticMem = false);
    const XMLElement *FirstChildElement(const char *name = 0) const;
    XMLElement *FirstChildElement(const char *name = 0);
    const XMLElement *LastChildElement(const char *name = 0) const;
    const XMLElement *NextSiblingElement(const char *name = 0) const;
    const XMLElement *PreviousSiblingElement(const char *name = 0) const;
    void DeleteChildren();
    void DeleteChild(XMLNode *node);
    XMLDocument *GetDocument();
    const XMLNode *FirstChild() const;
    XMLNode *FirstChild();
    XMLNode *InsertFirstChild(XMLNode *child);
    XMLNode *InsertEndChild(XMLNode *child);
    XMLNode *InsertAfterChild(XMLNode *prevChild, XMLNode *newChild);
    XMLNode *DeepClone(XMLDocument *document) const;
    void InsertChildPreamble(XMLNode *newChild) const;
    const XMLNode *Parent() const;
    const XMLNode *NextSibling() const;

protected:
    void Unlink(XMLNode *child);
    static void DeleteNode(XMLNode *node);
    const XMLElement *ToElementWithName(const char *name) const;
};

class __attribute__((visibility("hidden"))) XMLText : public XMLNode {
public:
    bool _isCData; // +0x34

    void SetCData(bool isCData);
    bool CData() const;

    // Stock _ZTV...7XMLTextE (0x0069c238, 80B): ToText (slot +0xc) and
    // const ToText (+0x24) override XMLNode's, ParseDeep (+0x4c) is
    // XMLText's own; other To* slots keep the XMLNode entries.
    virtual XMLText *ToText();
    virtual const XMLText *ToText() const;
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

class __attribute__((visibility("hidden"))) XMLComment : public XMLNode {
public:
    // Stock _ZTV...10XMLCommentE (0x0069c1e8, 80B): ToComment/const
    // ToComment and ParseDeep are XMLComment's own entries.
    virtual XMLComment *ToComment();
    virtual const XMLComment *ToComment() const;
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

class __attribute__((visibility("hidden"))) XMLDeclaration : public XMLNode {
public:
    // Stock _ZTV...14XMLDeclarationE (0x0069c198, 80B): ToDeclaration/
    // const ToDeclaration and ParseDeep are its own entries.
    virtual XMLDeclaration *ToDeclaration();
    virtual const XMLDeclaration *ToDeclaration() const;
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

class __attribute__((visibility("hidden"))) XMLUnknown : public XMLNode {
public:
    // Stock _ZTV...10XMLUnknownE (0x0069c148, 80B): ToUnknown/const
    // ToUnknown and ParseDeep are XMLUnknown's own entries.
    virtual XMLUnknown *ToUnknown();
    virtual const XMLUnknown *ToUnknown() const;
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);
};

class __attribute__((visibility("hidden"))) XMLAttribute {
public:
    mutable StrPair _name;   // +0x04
    mutable StrPair _value;  // +0x10
    int _parseLineNum;       // +0x1c
    XMLAttribute *_next;     // +0x20
    MemPool *_memPool;       // +0x24 (CreateAttribute 0x34c8a8 stores doc+0xdc MemPoolT<40>* here)

    virtual ~XMLAttribute();

    const char *Name() const;
    const char *Value() const;
    void SetName(const char *name);
    char *ParseDeep(char *p, bool processEntities, int *lineNum);
    const XMLAttribute *Next() const;

    XMLError QueryIntValue(int *value) const;
    XMLError QueryUnsignedValue(unsigned int *value) const;
    XMLError QueryInt64Value(int64_t *value) const;
    XMLError QueryBoolValue(bool *value) const;
    XMLError QueryFloatValue(float *value) const;
    XMLError QueryDoubleValue(double *value) const;

    void SetAttribute(const char *value);
    void SetAttribute(int value);
    void SetAttribute(unsigned value);
    void SetAttribute(int64_t value);
    void SetAttribute(bool value);
    void SetAttribute(double value);
    void SetAttribute(float value);
};

class __attribute__((visibility("hidden"))) XMLElement : public XMLNode {
public:
    // Stock _ZTV...10XMLElementE (0x0069c0f8, 80B): ToElement/const
    // ToElement, ShallowClone/ShallowEqual/Accept and ParseDeep are
    // XMLElement's own entries; other To* slots keep XMLNode's.
    virtual XMLElement *ToElement();
    virtual const XMLElement *ToElement() const;
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;
    virtual char *ParseDeep(char *p, StrPair *parentLeaving, int *lineNum);

    void DeleteAttribute(const char *name);
    static void DeleteAttribute(XMLAttribute *attribute);
    XMLAttribute *CreateAttribute();
    char *ParseAttributes(char *p, int *lineNum);
    const XMLAttribute *FirstAttribute() const;
    const char *Attribute(const char *name, const char *value = 0) const;
    const char *GetText() const;

    enum ElementClosingType {
        OPEN,
        CLOSED,
        CLOSING
    };

    ElementClosingType ClosingType() const;

    ElementClosingType _closingType; // +0x34
    XMLAttribute *_rootAttribute;    // +0x38

    const char *Name() const;
    void SetName(const char *str, bool staticMem = false);

    const XMLAttribute *FindAttribute(const char *name) const;
    XMLAttribute *FindOrCreateAttribute(const char *name);

    XMLError QueryIntAttribute(const char *name, int *value) const;
    XMLError QueryUnsignedAttribute(const char *name, unsigned int *value) const;
    XMLError QueryInt64Attribute(const char *name, int64_t *value) const;
    XMLError QueryBoolAttribute(const char *name, bool *value) const;
    XMLError QueryDoubleAttribute(const char *name, double *value) const;
    XMLError QueryFloatAttribute(const char *name, float *value) const;

    int IntAttribute(const char *name, int defaultValue = 0) const;
    unsigned UnsignedAttribute(const char *name, unsigned defaultValue = 0) const;
    int64_t Int64Attribute(const char *name, int64_t defaultValue = 0) const;
    bool BoolAttribute(const char *name, bool defaultValue = false) const;
    double DoubleAttribute(const char *name, double defaultValue = 0) const;
    float FloatAttribute(const char *name, float defaultValue = 0) const;

    void SetAttribute(const char *name, const char *value);

    void SetText(const char *inText);
    void SetText(int value);
    void SetText(unsigned value);
    void SetText(int64_t value);
    void SetText(bool value);
    void SetText(float value);
    void SetText(double value);

    XMLError QueryIntText(int *ival) const;
    XMLError QueryUnsignedText(unsigned *uval) const;
    XMLError QueryInt64Text(int64_t *uval) const;
    XMLError QueryBoolText(bool *bval) const;
    XMLError QueryDoubleText(double *dval) const;
    XMLError QueryFloatText(float *fval) const;

    int IntText(int defaultValue = 0) const;
    unsigned UnsignedText(unsigned defaultValue = 0) const;
    int64_t Int64Text(int64_t defaultValue = 0) const;
    bool BoolText(bool defaultValue = false) const;
    double DoubleText(double defaultValue = 0) const;
    float FloatText(float defaultValue = 0) const;
};

class __attribute__((visibility("hidden"))) XMLDocument : public XMLNode {
public:
    // Stock _ZTV...11XMLDocumentE (0x0069c0a8, 80B): ToDocument/const
    // ToDocument and ShallowClone/ShallowEqual/Accept are its own;
    // ParseDeep slot keeps the XMLNode entry (0x0034b159), so no
    // ParseDeep override is declared here.
    virtual XMLDocument *ToDocument();
    virtual const XMLDocument *ToDocument() const;
    virtual XMLNode *ShallowClone(XMLDocument *document) const;
    virtual bool ShallowEqual(const XMLNode *compare) const;
    virtual bool Accept(XMLVisitor *visitor) const;

    class DepthTracker {
    public:
        explicit DepthTracker(XMLDocument *document);
        ~DepthTracker();

    private:
        XMLDocument *_document;
    };

    void PushDepth();
    void PopDepth();

    bool _writeBOM;              // +0x34 (ctor 0x34cb2c strb [r3,#0x34])
    bool _processEntities;       // +0x35 (ctor strb [r3,#0x35])
    // +0x36..0x37: alignment hole before _errorID (ctor 0x34cb2c
    // never stores there); natural enum alignment reproduces it,
    // so no explicit pad member is needed.
    XMLError _errorID;           // +0x38 (ctor str [r3,#0x38])
    Whitespace _whitespaceMode;  // +0x3c (ctor str [r3,#0x3c]; NS1_10WhitespaceE)
    // mutable so ErrorStr() const calls non-const StrPair::GetStr, as
    // stock does (0x34d390 -> 0x34a210 _ZN...6GetStrEv; no _ZNK GetStr
    // symbol exists in firmwareExe .symtab). Same pattern as the
    // mutable _value/_name members above.
    mutable StrPair _errorStr;   // +0x40 (ctor StrPair at this+0x40)
    // Tail beyond _errorStr is ctor/dtor-proven (ctor 0x34cb2c
    // stores, pool ctor/dtor calls): _errorLineNum +0x4c,
    // _charBuffer +0x50, _parseCurLineNum +0x54, _parsingDepth
    // +0x58, DynArray<XMLNode*,10> +0x5c, then MemPoolT<60> +0x90,
    // MemPoolT<40> +0xdc, MemPoolT<56> +0x128, MemPoolT<52> +0x174.
    // DynArray/MemPoolT declarations above give those offsets
    // (DynArray<XMLNode*,10> is 52B: _mem + _pool[10] + 2 ints);
    // named as in lib_batch7_tinyxml2.cpp.
    int _errorLineNum;     // +0x4c (ctor str [r3,#0x4c])
    char *_charBuffer;     // +0x50 (ctor str [r3,#0x50])
    int _parseCurLineNum;  // +0x54 (ctor str [r3,#0x54])
    int _parsingDepth;     // +0x58 (ctor str [r3,#0x58]; PopDepth in lib_batch7)
    DynArray<XMLNode *, 10> _unlinked;  // +0x5c
    MemPoolT<60> _nodePool;             // +0x90
    MemPoolT<40> _attributePool;        // +0xdc
    MemPoolT<56> _elementPool;          // +0x128
    MemPoolT<52> _textPool;             // +0x174
    static const char *ErrorIDToName(XMLError errorID);
    // Stock _ZN12AlibabaCloud3OSS8tinyxml211XMLDocument11_errorNamesE:
    // GLOBAL HIDDEN OBJECT, 84B (21 entries), .data @0x006a0ee0.
    // Non-const element type keeps the definition in .data (a const
    // array lands in .rodata); size is the 21-entry count.
    static const char *_errorNames[];
    const char *ErrorStr() const;
    XMLComment *NewComment(const char *str);
    XMLText *NewText(const char *str);
    XMLDeclaration *NewDeclaration(const char *str = 0);
    XMLUnknown *NewUnknown(const char *str);
    XMLElement *NewElement(const char *name);
    void SetError(XMLError error, int lineNumber, const char *format, ...);
    bool SaveFile(const char *filename, bool compact = false) const;
    bool LoadFile(const char *filename);
    XMLNode *Parse(char *xml, int nBytes = -1);
    void Print(FILE *fp) const;
    template <class T, int SIZE>
    T *CreateUnlinkedNode(MemPoolT<SIZE> &pool);
    bool Error() const;
    char *Identify(char *p, XMLNode **node);
    void MarkInUse(XMLNode *node);
    bool HasBOM() const;
};

// --- XMLNode methods ---
// Weak copies at 0x00315a30/0x00315a4c also appear in the
// OssClientImpl TU; kept here in strict VA order (see TU header).
// Main XMLNode run at 0x0034ad70.. below.

// ADDRESS: FIRMWAREEXE 0x00315a30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode17FirstChildElementEPKc
XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::FirstChildElement(const char *name)
{
    return const_cast<XMLElement *>(const_cast<const XMLNode *>(this)->FirstChildElement(name));
}

// --- XMLElement methods ---
// Weak copy above the main run (XMLElement at 0x0034bf20.. and tail
// at 0x0034e730.. in VA order); see TU header.

// ADDRESS: FIRMWAREEXE 0x00315a4c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement4NameEv
const char *AlibabaCloud::OSS::tinyxml2::XMLElement::Name() const
{
    return Value();
}

// --- StrPair methods ---

// ADDRESS: FIRMWAREEXE 0x0034a088
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPair9ParseTextEPcPKciPi
char *AlibabaCloud::OSS::tinyxml2::StrPair::ParseText(char *p, const char *endTag, int flags, int *curLineNum)
{
    char *start = p;
    char endChar = endTag[0];
    size_t len = strlen(endTag);
    while (*p) {
        if (*p == endChar && strncmp(p, endTag, len) == 0) {
            Set(start, p, flags);
            return p + len;
        }
        if (*p == '\n') {
            ++*curLineNum;
        }
        ++p;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034a104
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPair9ParseNameEPc
char *AlibabaCloud::OSS::tinyxml2::StrPair::ParseName(char *p)
{
    if (!p || !*p) {
        return 0;
    }
    if (!XMLUtil::IsNameStartChar((unsigned char)*p)) {
        return 0;
    }
    char *start = p;
    ++p;
    while (*p && XMLUtil::IsNameChar((unsigned char)*p)) {
        ++p;
    }
    Set(start, p, 0);
    return p;
}

// --- XMLUtil methods ---

// ADDRESS: FIRMWAREEXE 0x0034a43c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil20SetBoolSerializationEPKcS4_
void AlibabaCloud::OSS::tinyxml2::XMLUtil::SetBoolSerialization(const char *pTrue, const char *pFalse)
{
    // Stock locals _ZZN...20SetBoolSerialization...7defTrue/8defFalse:
    // LOCAL 4B OBJECT in .data @0x006a0f34/0x006a0f38, each holding
    // "true"/"false" (disasm 0x34a450/0x34a466 loads them when the
    // argument is null, not the current writeBool* value).
    static const char *defTrue = "true";
    static const char *defFalse = "false";
    writeBoolTrue = pTrue ? pTrue : defTrue;
    writeBoolFalse = pFalse ? pFalse : defFalse;
}

// ADDRESS: FIRMWAREEXE 0x0034a48c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil7ReadBOMEPKcPb
const char *AlibabaCloud::OSS::tinyxml2::XMLUtil::ReadBOM(const char *p, bool *bom)
{
    *bom = false;
    const char *q = p;
    if ((unsigned char)*q == 0xef && (unsigned char)q[1] == 0xbb && (unsigned char)q[2] == 0xbf) {
        *bom = true;
        p += 3;
    }
    return p;
}

// --- XMLNode methods ---

// ADDRESS: FIRMWAREEXE 0x0034ad70
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode5ValueEv
const char *AlibabaCloud::OSS::tinyxml2::XMLNode::Value() const
{
    if (this->ToDocument())
        return 0;
    return _value.GetStr();
}

// ADDRESS: FIRMWAREEXE 0x0034adac
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode8SetValueEPKcb
void AlibabaCloud::OSS::tinyxml2::XMLNode::SetValue(const char *str, bool staticMem)
{
    if (staticMem) {
        _value.SetInternedStr(str);
    } else {
        _value.SetStr(str);
    }
}

// ADDRESS: FIRMWAREEXE 0x0034ae3c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode14DeleteChildrenEv
void AlibabaCloud::OSS::tinyxml2::XMLNode::DeleteChildren()
{
    while (_firstChild) {
        DeleteChild(_firstChild);
    }
    _firstChild = _lastChild = 0;
}

// ADDRESS: FIRMWAREEXE 0x0034ae70
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode6UnlinkEPS2_
void AlibabaCloud::OSS::tinyxml2::XMLNode::Unlink(XMLNode *child)
{
    if (_firstChild == child) {
        _firstChild = _firstChild->_next;
    }
    if (_lastChild == child) {
        _lastChild = _lastChild->_prev;
    }
    if (child->_prev) {
        child->_prev->_next = child->_next;
    }
    if (child->_next) {
        child->_next->_prev = child->_prev;
    }
    child->_next = 0;
    child->_prev = 0;
    child->_parent = 0;
}

// ADDRESS: FIRMWAREEXE 0x0034aee0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode11DeleteChildEPS2_
void AlibabaCloud::OSS::tinyxml2::XMLNode::DeleteChild(XMLNode *node)
{
    Unlink(node);
    DeleteNode(node);
}

// ADDRESS: FIRMWAREEXE 0x0034af00
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode14InsertEndChildEPS2_
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLNode::InsertEndChild(XMLNode *child)
{
    if (child->_document != _document) {
        return 0;
    }
    InsertChildPreamble(child);
    if (_lastChild) {
        _lastChild->_next = child;
        child->_prev = _lastChild;
        _lastChild = child;
        child->_next = 0;
    } else {
        _lastChild = child;
        _firstChild = _lastChild;
        child->_prev = 0;
        child->_next = 0;
    }
    child->_parent = this;
    return child;
}

// ADDRESS: FIRMWAREEXE 0x0034afe8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode16InsertAfterChildEPS2_S3_
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLNode::InsertAfterChild(XMLNode *prevChild, XMLNode *newChild)
{
    if (newChild->_document != _document) {
        return 0;
    }
    if (prevChild->_parent != this) {
        return 0;
    }
    if (prevChild == newChild) {
        return newChild;
    }
    if (!prevChild->_next) {
        return InsertEndChild(newChild);
    }
    InsertChildPreamble(newChild);
    newChild->_prev = prevChild;
    newChild->_next = prevChild->_next;
    prevChild->_next->_prev = newChild;
    prevChild->_next = newChild;
    newChild->_parent = this;
    return newChild;
}

// ADDRESS: FIRMWAREEXE 0x0034b068
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode17FirstChildElementEPKc
const XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::FirstChildElement(const char *name) const
{
    for (const XMLNode *node = _firstChild; node; node = node->_next) {
        const XMLElement *element = node->ToElementWithName(name);
        if (element) {
            return element;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034b0a4
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode16LastChildElementEPKc
const XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::LastChildElement(const char *name) const
{
    for (const XMLNode *node = _lastChild; node; node = node->_prev) {
        const XMLElement *element = node->ToElementWithName(name);
        if (element) {
            return element;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034b0e0
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode18NextSiblingElementEPKc
const XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::NextSiblingElement(const char *name) const
{
    for (const XMLNode *node = _next; node; node = node->_next) {
        const XMLElement *element = node->ToElementWithName(name);
        if (element) {
            return element;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034b11c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLNode22PreviousSiblingElementEPKc
const XMLElement *AlibabaCloud::OSS::tinyxml2::XMLNode::PreviousSiblingElement(const char *name) const
{
    for (const XMLNode *node = _prev; node; node = node->_prev) {
        const XMLElement *element = node->ToElementWithName(name);
        if (element) {
            return element;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034b418
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLNode10DeleteNodeEPS2_
void AlibabaCloud::OSS::tinyxml2::XMLNode::DeleteNode(XMLNode *node)
{
    if (!node) {
        return;
    }
    if (!node->ToDocument()) {
        node->_document->MarkInUse(node);
    }
    MemPool *pool = node->_memPool;
    node->~XMLNode();
    pool->Free(node);
}

// --- XMLText methods ---

// ADDRESS: FIRMWAREEXE 0x0034b5ec
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLText12ShallowCloneEPNS1_11XMLDocumentE
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLText::ShallowClone(XMLDocument *doc) const
{
    if (!doc) {
        doc = _document;
    }
    XMLText *text = doc->NewText(Value());
    text->SetCData(this->CData());
    return text;
}

// ADDRESS: FIRMWAREEXE 0x0034b630
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLText12ShallowEqualEPKNS1_7XMLNodeE
bool AlibabaCloud::OSS::tinyxml2::XMLText::ShallowEqual(const XMLNode *compare) const
{
    const XMLText *text = compare->ToText();
    return (text && XMLUtil::StringEqual(text->Value(), Value()));
}

// ADDRESS: FIRMWAREEXE 0x0034b684
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml27XMLText6AcceptEPNS1_10XMLVisitorE
bool AlibabaCloud::OSS::tinyxml2::XMLText::Accept(XMLVisitor *visitor) const
{
    return visitor->Visit(*this);
}

// --- XMLComment methods ---

// ADDRESS: FIRMWAREEXE 0x0034b774
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLComment12ShallowCloneEPNS1_11XMLDocumentE
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLComment::ShallowClone(XMLDocument *doc) const
{
    if (!doc) {
        doc = _document;
    }
    XMLComment *comment = doc->NewComment(Value());
    return comment;
}

// ADDRESS: FIRMWAREEXE 0x0034b7a8
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLComment12ShallowEqualEPKNS1_7XMLNodeE
bool AlibabaCloud::OSS::tinyxml2::XMLComment::ShallowEqual(const XMLNode *compare) const
{
    const XMLComment *comment = compare->ToComment();
    return (comment && XMLUtil::StringEqual(comment->Value(), Value()));
}

// ADDRESS: FIRMWAREEXE 0x0034b7fc
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLComment6AcceptEPNS1_10XMLVisitorE
bool AlibabaCloud::OSS::tinyxml2::XMLComment::Accept(XMLVisitor *visitor) const
{
    return visitor->Visit(*this);
}

// --- XMLDeclaration methods ---

// ADDRESS: FIRMWAREEXE 0x0034b8ec
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml214XMLDeclaration12ShallowCloneEPNS1_11XMLDocumentE
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLDeclaration::ShallowClone(XMLDocument *doc) const
{
    if (!doc) {
        doc = _document;
    }
    XMLDeclaration *dec = doc->NewDeclaration(Value());
    return dec;
}

// ADDRESS: FIRMWAREEXE 0x0034b920
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml214XMLDeclaration12ShallowEqualEPKNS1_7XMLNodeE
bool AlibabaCloud::OSS::tinyxml2::XMLDeclaration::ShallowEqual(const XMLNode *compare) const
{
    const XMLDeclaration *declaration = compare->ToDeclaration();
    return (declaration && XMLUtil::StringEqual(declaration->Value(), Value()));
}

// ADDRESS: FIRMWAREEXE 0x0034b974
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml214XMLDeclaration6AcceptEPNS1_10XMLVisitorE
bool AlibabaCloud::OSS::tinyxml2::XMLDeclaration::Accept(XMLVisitor *visitor) const
{
    return visitor->Visit(*this);
}

// --- XMLUnknown methods ---

// ADDRESS: FIRMWAREEXE 0x0034ba64
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLUnknown12ShallowCloneEPNS1_11XMLDocumentE
XMLNode *AlibabaCloud::OSS::tinyxml2::XMLUnknown::ShallowClone(XMLDocument *doc) const
{
    if (!doc) {
        doc = _document;
    }
    XMLUnknown *text = doc->NewUnknown(Value());
    return text;
}

// ADDRESS: FIRMWAREEXE 0x0034ba98
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLUnknown12ShallowEqualEPKNS1_7XMLNodeE
bool AlibabaCloud::OSS::tinyxml2::XMLUnknown::ShallowEqual(const XMLNode *compare) const
{
    const XMLUnknown *unknown = compare->ToUnknown();
    return (unknown && XMLUtil::StringEqual(unknown->Value(), Value()));
}

// ADDRESS: FIRMWAREEXE 0x0034baec
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLUnknown6AcceptEPNS1_10XMLVisitorE
bool AlibabaCloud::OSS::tinyxml2::XMLUnknown::Accept(XMLVisitor *visitor) const
{
    return visitor->Visit(*this);
}

// --- XMLAttribute methods ---

// ADDRESS: FIRMWAREEXE 0x0034bb10
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute4NameEv
const char *AlibabaCloud::OSS::tinyxml2::XMLAttribute::Name() const
{
    return _name.GetStr();
}

// ADDRESS: FIRMWAREEXE 0x0034bb2c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute5ValueEv
const char *AlibabaCloud::OSS::tinyxml2::XMLAttribute::Value() const
{
    return _value.GetStr();
}

// ADDRESS: FIRMWAREEXE 0x0034bbf0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute7SetNameEPKc
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetName(const char *n)
{
    _name.SetStr(n);
}

// ADDRESS: FIRMWAREEXE 0x0034bc10
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute13QueryIntValueEPi
XMLError AlibabaCloud::OSS::tinyxml2::XMLAttribute::QueryIntValue(int *value) const
{
    if (XMLUtil::ToInt(Value(), value)) {
        return XML_SUCCESS;
    }
    return XML_WRONG_ATTRIBUTE_TYPE;
}

// ADDRESS: FIRMWAREEXE 0x0034bc40
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute18QueryUnsignedValueEPj
XMLError AlibabaCloud::OSS::tinyxml2::XMLAttribute::QueryUnsignedValue(unsigned int *value) const
{
    if (XMLUtil::ToUnsigned(Value(), value)) {
        return XML_SUCCESS;
    }
    return XML_WRONG_ATTRIBUTE_TYPE;
}

// ADDRESS: FIRMWAREEXE 0x0034bc70
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute15QueryInt64ValueEPx
XMLError AlibabaCloud::OSS::tinyxml2::XMLAttribute::QueryInt64Value(int64_t *value) const
{
    if (XMLUtil::ToInt64(Value(), value)) {
        return XML_SUCCESS;
    }
    return XML_WRONG_ATTRIBUTE_TYPE;
}

// ADDRESS: FIRMWAREEXE 0x0034bca0
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute14QueryBoolValueEPb
XMLError AlibabaCloud::OSS::tinyxml2::XMLAttribute::QueryBoolValue(bool *value) const
{
    if (XMLUtil::ToBool(Value(), value)) {
        return XML_SUCCESS;
    }
    return XML_WRONG_ATTRIBUTE_TYPE;
}

// ADDRESS: FIRMWAREEXE 0x0034bcd0
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute15QueryFloatValueEPf
XMLError AlibabaCloud::OSS::tinyxml2::XMLAttribute::QueryFloatValue(float *value) const
{
    if (XMLUtil::ToFloat(Value(), value)) {
        return XML_SUCCESS;
    }
    return XML_WRONG_ATTRIBUTE_TYPE;
}

// ADDRESS: FIRMWAREEXE 0x0034bd00
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml212XMLAttribute16QueryDoubleValueEPd
XMLError AlibabaCloud::OSS::tinyxml2::XMLAttribute::QueryDoubleValue(double *value) const
{
    if (XMLUtil::ToDouble(Value(), value)) {
        return XML_SUCCESS;
    }
    return XML_WRONG_ATTRIBUTE_TYPE;
}

// ADDRESS: FIRMWAREEXE 0x0034bd30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEPKc
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(const char *v)
{
    _value.SetStr(v);
}

// ADDRESS: FIRMWAREEXE 0x0034bd50
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEi
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(int v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    _value.SetStr(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034bd80
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEj
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(unsigned v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    _value.SetStr(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034bdb0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEx
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(int64_t v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    _value.SetStr(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034bde0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEb
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(bool v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    _value.SetStr(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034be10
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEd
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(double v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    _value.SetStr(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034be40
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml212XMLAttribute12SetAttributeEf
void AlibabaCloud::OSS::tinyxml2::XMLAttribute::SetAttribute(float v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    _value.SetStr(buf);
}

// --- XMLElement methods ---

// ADDRESS: FIRMWAREEXE 0x0034bf20
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement13FindAttributeEPKc
const XMLAttribute *AlibabaCloud::OSS::tinyxml2::XMLElement::FindAttribute(const char *name) const
{
    for (const XMLAttribute *a = _rootAttribute; a; a = a->_next) {
        if (XMLUtil::StringEqual(a->Name(), name, 0x7fffffff)) {
            return a;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034bf68
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement9AttributeEPKcS4_
const char *AlibabaCloud::OSS::tinyxml2::XMLElement::Attribute(const char *name, const char *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return 0;
    }
    if (!value || XMLUtil::StringEqual(a->Value(), value, 0x7fffffff)) {
        return a->Value();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034bfc8
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement12IntAttributeEPKci
int AlibabaCloud::OSS::tinyxml2::XMLElement::IntAttribute(const char *name, int defaultValue) const
{
    int i = defaultValue;
    QueryIntAttribute(name, &i);
    return i;
}

// ADDRESS: FIRMWAREEXE 0x0034bff0
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement17UnsignedAttributeEPKcj
unsigned AlibabaCloud::OSS::tinyxml2::XMLElement::UnsignedAttribute(const char *name, unsigned defaultValue) const
{
    unsigned i = defaultValue;
    QueryUnsignedAttribute(name, &i);
    return i;
}

// ADDRESS: FIRMWAREEXE 0x0034c018
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement14Int64AttributeEPKcx
int64_t AlibabaCloud::OSS::tinyxml2::XMLElement::Int64Attribute(const char *name, int64_t defaultValue) const
{
    int64_t i = defaultValue;
    QueryInt64Attribute(name, &i);
    return i;
}

// ADDRESS: FIRMWAREEXE 0x0034c04c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement13BoolAttributeEPKcb
bool AlibabaCloud::OSS::tinyxml2::XMLElement::BoolAttribute(const char *name, bool defaultValue) const
{
    bool b = defaultValue;
    QueryBoolAttribute(name, &b);
    return b;
}

// ADDRESS: FIRMWAREEXE 0x0034c078
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement15DoubleAttributeEPKcd
double AlibabaCloud::OSS::tinyxml2::XMLElement::DoubleAttribute(const char *name, double defaultValue) const
{
    double d = defaultValue;
    QueryDoubleAttribute(name, &d);
    return d;
}

// ADDRESS: FIRMWAREEXE 0x0034c0ac
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement14FloatAttributeEPKcf
float AlibabaCloud::OSS::tinyxml2::XMLElement::FloatAttribute(const char *name, float defaultValue) const
{
    float f = defaultValue;
    QueryFloatAttribute(name, &f);
    return f;
}

// ADDRESS: FIRMWAREEXE 0x0034c0d4
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement7GetTextEv
const char *AlibabaCloud::OSS::tinyxml2::XMLElement::GetText() const
{
    if (FirstChild() && FirstChild()->ToText()) {
        return FirstChild()->Value();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0034c12c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEPKc
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(const char *inText)
{
    if (FirstChild() && FirstChild()->ToText()) {
        FirstChild()->SetValue(inText, false);
    } else {
        XMLText *text = GetDocument()->NewText(inText);
        InsertFirstChild(text);
    }
}

// ADDRESS: FIRMWAREEXE 0x0034c1a4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEi
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(int v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    SetText(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034c1d0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEj
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(unsigned v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    SetText(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034c1fc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEx
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(int64_t v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    SetText(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034c228
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEb
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(bool v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    SetText(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034c254
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEf
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(float v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    SetText(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034c280
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetTextEd
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetText(double v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    SetText(buf);
}

// ADDRESS: FIRMWAREEXE 0x0034c2ac
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement12QueryIntTextEPi
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryIntText(int *ival) const
{
    if (FirstChild() && FirstChild()->ToText()) {
        const char *text = FirstChild()->Value();
        if (XMLUtil::ToInt(text, ival)) {
            return XML_SUCCESS;
        }
        return XML_CAN_NOT_CONVERT_TEXT;
    }
    return XML_NO_TEXT_NODE;
}

// ADDRESS: FIRMWAREEXE 0x0034c31c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement17QueryUnsignedTextEPj
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryUnsignedText(unsigned *uval) const
{
    if (FirstChild() && FirstChild()->ToText()) {
        const char *text = FirstChild()->Value();
        if (XMLUtil::ToUnsigned(text, uval)) {
            return XML_SUCCESS;
        }
        return XML_CAN_NOT_CONVERT_TEXT;
    }
    return XML_NO_TEXT_NODE;
}

// ADDRESS: FIRMWAREEXE 0x0034c38c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement14QueryInt64TextEPx
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryInt64Text(int64_t *uval) const
{
    if (FirstChild() && FirstChild()->ToText()) {
        const char *text = FirstChild()->Value();
        if (XMLUtil::ToInt64(text, uval)) {
            return XML_SUCCESS;
        }
        return XML_CAN_NOT_CONVERT_TEXT;
    }
    return XML_NO_TEXT_NODE;
}

// ADDRESS: FIRMWAREEXE 0x0034c3fc
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement13QueryBoolTextEPb
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryBoolText(bool *bval) const
{
    if (FirstChild() && FirstChild()->ToText()) {
        const char *text = FirstChild()->Value();
        if (XMLUtil::ToBool(text, bval)) {
            return XML_SUCCESS;
        }
        return XML_CAN_NOT_CONVERT_TEXT;
    }
    return XML_NO_TEXT_NODE;
}

// ADDRESS: FIRMWAREEXE 0x0034c46c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement15QueryDoubleTextEPd
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryDoubleText(double *dval) const
{
    if (FirstChild() && FirstChild()->ToText()) {
        const char *text = FirstChild()->Value();
        if (XMLUtil::ToDouble(text, dval)) {
            return XML_SUCCESS;
        }
        return XML_CAN_NOT_CONVERT_TEXT;
    }
    return XML_NO_TEXT_NODE;
}

// ADDRESS: FIRMWAREEXE 0x0034c4dc
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement14QueryFloatTextEPf
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryFloatText(float *fval) const
{
    if (FirstChild() && FirstChild()->ToText()) {
        const char *text = FirstChild()->Value();
        if (XMLUtil::ToFloat(text, fval)) {
            return XML_SUCCESS;
        }
        return XML_CAN_NOT_CONVERT_TEXT;
    }
    return XML_NO_TEXT_NODE;
}

// ADDRESS: FIRMWAREEXE 0x0034c54c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement7IntTextEi
int AlibabaCloud::OSS::tinyxml2::XMLElement::IntText(int defaultValue) const
{
    int i = defaultValue;
    QueryIntText(&i);
    return i;
}

// ADDRESS: FIRMWAREEXE 0x0034c570
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement12UnsignedTextEj
unsigned AlibabaCloud::OSS::tinyxml2::XMLElement::UnsignedText(unsigned defaultValue) const
{
    unsigned i = defaultValue;
    QueryUnsignedText(&i);
    return i;
}

// ADDRESS: FIRMWAREEXE 0x0034c594
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement9Int64TextEx
int64_t AlibabaCloud::OSS::tinyxml2::XMLElement::Int64Text(int64_t defaultValue) const
{
    int64_t i = defaultValue;
    QueryInt64Text(&i);
    return i;
}

// ADDRESS: FIRMWAREEXE 0x0034c5c4
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement8BoolTextEb
bool AlibabaCloud::OSS::tinyxml2::XMLElement::BoolText(bool defaultValue) const
{
    bool b = defaultValue;
    QueryBoolText(&b);
    return b;
}

// ADDRESS: FIRMWAREEXE 0x0034c5ec
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement10DoubleTextEd
double AlibabaCloud::OSS::tinyxml2::XMLElement::DoubleText(double defaultValue) const
{
    double d = defaultValue;
    QueryDoubleText(&d);
    return d;
}

// ADDRESS: FIRMWAREEXE 0x0034c61c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement9FloatTextEf
float AlibabaCloud::OSS::tinyxml2::XMLElement::FloatText(float defaultValue) const
{
    float f = defaultValue;
    QueryFloatText(&f);
    return f;
}

// ADDRESS: FIRMWAREEXE 0x0034c640
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement21FindOrCreateAttributeEPKc
XMLAttribute *AlibabaCloud::OSS::tinyxml2::XMLElement::FindOrCreateAttribute(const char *name)
{
    XMLAttribute *prev = 0;
    XMLAttribute *a = 0;
    a = _rootAttribute;
    while (a) {
        if (XMLUtil::StringEqual(a->Name(), name, 0x7fffffff)) {
            break;
        }
        prev = a;
        a = a->_next;
    }
    if (!a) {
        a = CreateAttribute();
        if (prev) {
            prev->_next = a;
        } else {
            _rootAttribute = a;
        }
        a->SetName(name);
    }
    return a;
}

// ADDRESS: FIRMWAREEXE 0x0034c6bc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement15DeleteAttributeEPKc
void AlibabaCloud::OSS::tinyxml2::XMLElement::DeleteAttribute(const char *name)
{
    XMLAttribute *prev = 0;
    XMLAttribute *a = _rootAttribute;
    while (a) {
        if (XMLUtil::StringEqual(name, a->Name(), 0x7fffffff)) {
            if (prev) {
                prev->_next = a->_next;
            } else {
                _rootAttribute = a->_next;
            }
            DeleteAttribute(a);
            return;
        }
        prev = a;
        a = a->_next;
    }
}

// ADDRESS: FIRMWAREEXE 0x0034c874
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement15DeleteAttributeEPNS1_12XMLAttributeE
void AlibabaCloud::OSS::tinyxml2::XMLElement::DeleteAttribute(XMLAttribute *attribute)
{
    if (!attribute) {
        return;
    }
    MemPool *pool = attribute->_memPool;
    attribute->~XMLAttribute();
    pool->Free(attribute);
}

// --- XMLDocument methods ---

// Stock XMLDocument::_errorNames definition (see declaration above):
// ErrorIDToName loads it via movw/movt + R_ARM_THM_MOVW_ABS_NC/MOVT_ABS
// against this symbol (stock: PC-relative ldr/add at 0x0034d368).
// Stock bind HIDDEN (.symtab 0x6a0ee0, 84B .data sec25).
__attribute__((visibility("hidden"))) const char *AlibabaCloud::OSS::tinyxml2::XMLDocument::_errorNames[] = {
    "XML_SUCCESS",
    "XML_NO_ATTRIBUTE",
    "XML_WRONG_ATTRIBUTE_TYPE",
    "XML_ERROR_FILE_NOT_FOUND",
    "XML_ERROR_FILE_COULD_NOT_BE_OPENED",
    "XML_ERROR_FILE_READ_ERROR",
    "UNUSED_XML_ERROR_ELEMENT_MISMATCH",
    "XML_ERROR_PARSING_ELEMENT",
    "XML_ERROR_PARSING_ATTRIBUTE",
    "UNUSED_XML_ERROR_IDENTIFYING_TAG",
    "XML_ERROR_PARSING_TEXT",
    "XML_ERROR_PARSING_CDATA",
    "XML_ERROR_PARSING_COMMENT",
    "XML_ERROR_PARSING_DECLARATION",
    "XML_ERROR_PARSING_UNKNOWN",
    "XML_ERROR_EMPTY_DOCUMENT",
    "XML_ERROR_MISMATCHED_ELEMENT",
    "XML_ERROR_PARSING",
    "XML_CAN_NOT_CONVERT_TEXT",
    "XML_NO_TEXT_NODE",
    "XML_ELEMENT_DEPTH_EXCEEDED",
};

// ADDRESS: FIRMWAREEXE 0x0034d348
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml211XMLDocument13ErrorIDToNameENS1_8XMLErrorE
const char *AlibabaCloud::OSS::tinyxml2::XMLDocument::ErrorIDToName(XMLError errorID)
{
    const char *ret = _errorNames[errorID];
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x0034d36c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml211XMLDocument8ErrorStrEv
const char *AlibabaCloud::OSS::tinyxml2::XMLDocument::ErrorStr() const
{
    if (_errorStr.Empty()) {
        return "";
    }
    return _errorStr.GetStr();
}

// --- XMLElement methods (tail run; main run at 0x0034bf20.. above,
// split only by strict VA order: XMLDocument sits between at
// 0x0034d348..0x0034d36c) ---

// ADDRESS: FIRMWAREEXE 0x0034e730
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement7SetNameEPKcb
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetName(const char *str, bool staticMem)
{
    SetValue(str, staticMem);
}

// ADDRESS: FIRMWAREEXE 0x0034e778
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement17QueryIntAttributeEPKcPi
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryIntAttribute(const char *name, int *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return XML_NO_ATTRIBUTE;
    }
    return a->QueryIntValue(value);
}

// ADDRESS: FIRMWAREEXE 0x0034e7ac
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement22QueryUnsignedAttributeEPKcPj
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryUnsignedAttribute(const char *name, unsigned int *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return XML_NO_ATTRIBUTE;
    }
    return a->QueryUnsignedValue(value);
}

// ADDRESS: FIRMWAREEXE 0x0034e7e0
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement19QueryInt64AttributeEPKcPx
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryInt64Attribute(const char *name, int64_t *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return XML_NO_ATTRIBUTE;
    }
    return a->QueryInt64Value(value);
}

// ADDRESS: FIRMWAREEXE 0x0034e814
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement18QueryBoolAttributeEPKcPb
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryBoolAttribute(const char *name, bool *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return XML_NO_ATTRIBUTE;
    }
    return a->QueryBoolValue(value);
}

// ADDRESS: FIRMWAREEXE 0x0034e848
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement20QueryDoubleAttributeEPKcPd
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryDoubleAttribute(const char *name, double *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return XML_NO_ATTRIBUTE;
    }
    return a->QueryDoubleValue(value);
}

// ADDRESS: FIRMWAREEXE 0x0034e87c
// SYMBOL: _ZNK12AlibabaCloud3OSS8tinyxml210XMLElement19QueryFloatAttributeEPKcPf
XMLError AlibabaCloud::OSS::tinyxml2::XMLElement::QueryFloatAttribute(const char *name, float *value) const
{
    const XMLAttribute *a = FindAttribute(name);
    if (!a) {
        return XML_NO_ATTRIBUTE;
    }
    return a->QueryFloatValue(value);
}

// ADDRESS: FIRMWAREEXE 0x0034e8b0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLElement12SetAttributeEPKcS4_
void AlibabaCloud::OSS::tinyxml2::XMLElement::SetAttribute(const char *name, const char *value)
{
    XMLAttribute *a = FindOrCreateAttribute(name);
    a->SetAttribute(value);
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
