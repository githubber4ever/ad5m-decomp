#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdarg.h>

// Stock TIXML_VSCPRINTF is a file-local function at global scope
// (_ZL15TIXML_VSCPRINTFPKcSt9__va_list @0x00349f68, RELOC-bound via
// match-lib in another TU); declaration-only here (global scope, so
// the Print call relocates to the stock local symbol name).
static int TIXML_VSCPRINTF(const char* format, va_list va);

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

class XMLDocument;
class XMLNode;
class XMLElement;
class XMLComment;
class XMLText;
class XMLDeclaration;
class XMLAttribute;
class XMLUnknown;
class XMLVisitor;

// TU layout: single -O0 -fPIC -fno-exceptions library TU
// (AlibabaCloud::OSS::tinyxml2, embedded tinyxml2 in
// third_party/aliyun-oss-cpp-sdk/sdk/src/external/tinyxml2).
// Attribution: all 36 bodies are LIBRARY, never FUNCTION/GAME.
// Toml rows 0x00349fa4/0x0034a7e4/0x0034a930/0x0034aa30/0x0034b728/
// 0x0034b8a0/0x0034ba18/0x0034d598/0x0034d600/0x0034d654 (10) are
// sourceless match-lib LIBRARY rows (kind=LIBRARY, note tinyxml2
// (aliyun-oss-cpp-sdk), no file=): their bodies live here
// (RELOC-verified, cf. SYMBOL annotation lines below), but plain
// `rebrew source binding rebind <va> src/firmwareexe/lib_batch9_oss_tinyxml2.cpp`
// currently fails (`target FIRMWAREEXE must compile one unambiguous
// definition of '_ZN12AlibabaCloud3OSS8tinyxml27StrPair10TransferToEPS2_'`;
// even already-bound VAs in this file fail the same check), and plain
// `source register` aborts (`FIRMWAREEXE.0x349fa4 names
// '_ZN12AlibabaCloud3OSS8tinyxml27StrPair10TransferToEPS2_'; use
// source rename`); rebind only via a reviewed binding with the stock
// mangled symbol once rebrew's unambiguous-definition check passes,
// never by hand-editing the toml.
// Class decls hoisted above; bodies grouped class-owned contiguous
// (out-of-line definitions, no codegen dependence on sibling order;
// VA anchors unchanged): StrPair 0x00349fa4..0x00349ff0, XMLUtil
// 0x0034a79c..0x0034aa30, XMLComment 0x0034b6a8..0x0034b728,
// XMLDeclaration 0x0034b820..0x0034b8a0, XMLUnknown
// 0x0034b998..0x0034ba18, XMLPrinter Print/Write(data,size)/Putc/
// Write(const char*) 0x0034eab8/Visit* 0x0034d598..0x0034eab8 (Write
// overload consolidated beside the other Write/Putc bodies, before
// Visit*; stock VA 0x0034eab8 still anchors it), XMLVisitor dtor+
// ctor 0x0034e130/0x0034eadc, XMLText 0x0034e570..0x0034e5a4,
// LongFits...::Fits 0x0034f1dc. Consolidation 2026-12-15: former
// order stranded Write(const char*) between the Visit* bodies and
// XMLVisitor (split XMLPrinter + interleaved XMLVisitor); now
// XMLPrinter is one contiguous block and XMLVisitor D1+C1 are
// contiguous — pure in-file reorder, same -O0 -fPIC flags.
// Original TU (.symtab FILE tinyxml2.cpp): FUNC range covering
// StrPair/XMLUtil/XMLComment/XMLDeclaration/XMLUnknown/XMLPrinter/
// XMLVisitor/XMLText/LongFits contiguously (0x00349f68..0x0034ce98
// locals + globals to 0x0034f1dc); writeBoolTrue/False @0x6a0ed8/0x6a0edc
// GLOBAL HIDDEN OBJECT sec25. Sibling tinyxml2_extra.cpp (85 of its
// 87 anchors STT_FILE tinyxml2.cpp; 2 weak copies from OssClientImpl.cc
// at 0x00315a30/0x00315a4c) holds disjoint VAs (no VA overlap here),
// but its 64 bound rows are non-PIC -O0 -std=gnu++11 -fno-exceptions
// vs this TU's -O0 -fPIC rows, so flag classes differ.
// Live recheck 2026-12-14 (rebrew 6.154.0, both files now in lane
// scope): `source rehome 0x00349ff0=src/firmwareexe/tinyxml2_extra.cpp
// --dry-run` errors "does not define StrPair::Reset" (extra TU lacks
// this body); `source binding rebind 0x00349ff0 ... --dry-run` errors
// "must compile one unambiguous definition of '...StrPair::Reset'"
// while both class stubs define it; explicit --symbol/--va/--size
// test of this file's Reset under extra's non-PIC flags gives
// SIZE_MISMATCH 62/76B (PIC inflates tail). Merge therefore needs
// stub-header unification + flag/toml rebind in one toml-lane change.
// Never merge -O0 tinyxml2 with -O2 Qt TUs.
// Consolidation: rename to tinyxml2_oss.cpp needs a new file +
// toml rebind (10 sourceless rows above) outside allowed paths;
// bodies stay VA-ordered within this single -O0 -fPIC TU.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only):
// upstream `match-lib --source-dir
// ../../third_party/aliyun-oss-cpp-sdk/sdk/src/external/tinyxml2/tinyxml2.cpp
// --include ../../third_party/aliyun-oss-cpp-sdk/sdk/src/external
// --cflags -O0 -fPIC -fno-exceptions` (--include must be the
// external/ parent so <tinyxml2/tinyxml2.h> resolves; the
// tinyxml2/ dir itself fails) matches 357 (95 EXACT + 262 RELOC,
// 24244B), all already LIBRARY rows: 26 bound to this TU, 228
// bound to sibling tinyxml2 TUs, 103 sourceless -- 0 new rows,
// 0 FUNCTION conflicts. This TU at its row flags matches 41
// (1 EXACT + 40 RELOC, 2218B): same 26 bound + the 10 sourceless
// rows above + 5 D0 dtors bound to lib_batch7_tinyxml2.cpp
// (@0x0034b708/0x0034b880/0x0034b9f8/0x0034e15c/0x0034e5d8) --
// emission overlap only, VA ownership stays with the sibling TU.
// Non-PIC -O0 -fno-exceptions matches fewer (286), so -fPIC is
// the winning class for this TU's rows.

template<bool>
struct LongFitsIntoSizeTMinusOne {
    static bool Fits(unsigned long value);
};

/* Stock .symtab: XMLUtil/XMLNode/XMLPrinter funcs+vtables are
 * GLOBAL HIDDEN (cf. tinyxml2.cpp); StrPair stays DEFAULT. */
class __attribute__((visibility("hidden"))) XMLDocument {
public:
    void SetError(XMLError error, int lineNum, const char* format, ...);
};

class __attribute__((visibility("hidden"))) XMLUtil {
public:
    static void ToStr(int v, char* buffer, int bufferSize);
    static void ToStr(unsigned v, char* buffer, int bufferSize);
    static void ToStr(bool v, char* buffer, int bufferSize);
    static void ToStr(float v, char* buffer, int bufferSize);
    static void ToStr(double v, char* buffer, int bufferSize);
    static void ToStr(int64_t v, char* buffer, int bufferSize);
    static bool ToInt(const char* str, int* value);
    static bool ToUnsigned(const char* str, unsigned* value);
    static bool ToBool(const char* str, bool* value);
    static bool ToFloat(const char* str, float* value);
    static bool ToDouble(const char* str, double* value);
    static bool ToInt64(const char* str, int64_t* value);
    static bool StringEqual(const char* a, const char* b, int len);
    static const char* writeBoolTrue;
    static const char* writeBoolFalse;
};

class StrPair {
public:
    enum { NEEDS_DELETE = 0x200, NEEDS_NEWLINE_NORMALIZATION = 0x02, COMMENT = 0x02 };
    void Reset();
    void TransferTo(StrPair* other);
    char* ParseText(char* p, const char* endTag, int flags, int* curLineNumPtr);
private:
    int _flags;
    char* _start;
    char* _end;
};

class __attribute__((visibility("hidden"))) XMLNode {
public:
    // Canonical tinyxml2 layout (tinyxml2_extra.cpp XMLNode; offsets
    // proven by _firstChild/_lastChild/_prev/_next walks there):
    // vptr +0x00, then:
    XMLDocument* _document;  // +0x04
    XMLNode* _parent;        // +0x08
    StrPair _value;          // +0x0c (12B -> 0x18)
    int _parseLineNum;       // +0x18
    XMLNode* _firstChild;    // +0x1c
    XMLNode* _lastChild;     // +0x20
    XMLNode* _prev;          // +0x24
    XMLNode* _next;          // +0x28
    void* _userData;         // +0x2c
    void* _memPool;          // +0x30 (sizeof == 0x34)

    // Stock _ZTVN...XMLNodeE @0x69e040 (80B, .data.rel.ro): slots
    // 0-11 To* (non-const then const), 12-14 ShallowClone/
    // ShallowEqual/Accept (pure in base), 15-16 ~XMLNode (NULL,NULL
    // in abstract base, concrete D1/D0 in derived vtables),
    // 17 ParseDeep. Declaring only ~XMLNode here emitted 16B
    // derived vtables (_ZTV...XMLCommentE etc.) whose slot layout
    // diverges from stock 80B vtables at e.g. 0x69c1e8; pure dtor
    // between Accept and ParseDeep keeps stock slot order (cf.
    // tinyxml2.cpp/tinyxml2_extra.cpp XMLNode). Declared-only:
    // bodies live in sibling TUs; this TU defines only derived
    // ctors/dtors, whose vptr stores reference these vtables.
    explicit XMLNode(XMLDocument* doc);
    virtual XMLElement* ToElement();
    virtual XMLText* ToText();
    virtual XMLComment* ToComment();
    virtual XMLDocument* ToDocument();
    virtual XMLDeclaration* ToDeclaration();
    virtual XMLUnknown* ToUnknown();
    virtual const XMLElement* ToElement() const;
    virtual const XMLText* ToText() const;
    virtual const XMLComment* ToComment() const;
    virtual const XMLDocument* ToDocument() const;
    virtual const XMLDeclaration* ToDeclaration() const;
    virtual const XMLUnknown* ToUnknown() const;
    virtual XMLNode* ShallowClone(XMLDocument* document) const = 0;
    virtual bool ShallowEqual(const XMLNode* compare) const = 0;
    virtual bool Accept(XMLVisitor* visitor) const = 0;
    virtual ~XMLNode() = 0;
    virtual char* ParseDeep(char* p, StrPair* pair, int* curLineNumPtr);
    const char* Value() const;
};

class __attribute__((visibility("hidden"))) XMLComment : public XMLNode {
public:
    explicit XMLComment(XMLDocument* doc);
    virtual XMLComment* ToComment();
    virtual const XMLComment* ToComment() const;
    virtual XMLNode* ShallowClone(XMLDocument* document) const;
    virtual bool ShallowEqual(const XMLNode* compare) const;
    virtual bool Accept(XMLVisitor* visitor) const;
    virtual ~XMLComment();
    // Stock _ZTV...10XMLCommentE @0x69c1e8 (80B): slot 17 ParseDeep
    // is XMLComment::ParseDeep @0x34b729, not XMLNode's. Declared-only
    // (body in sibling TU, cf. tinyxml2_extra.cpp) so this TU's
    // external vtable reference carries the stock slot.
    virtual char* ParseDeep(char* p, StrPair* pair, int* curLineNumPtr);
};

class __attribute__((visibility("hidden"))) XMLDeclaration : public XMLNode {
public:
    explicit XMLDeclaration(XMLDocument* doc);
    virtual XMLDeclaration* ToDeclaration();
    virtual const XMLDeclaration* ToDeclaration() const;
    virtual XMLNode* ShallowClone(XMLDocument* document) const;
    virtual bool ShallowEqual(const XMLNode* compare) const;
    virtual bool Accept(XMLVisitor* visitor) const;
    virtual ~XMLDeclaration();
    // Stock _ZTV...14XMLDeclarationE @0x69c198 (80B): slot 17
    // ParseDeep is XMLDeclaration::ParseDeep @0x34b8a1 (declared-only).
    virtual char* ParseDeep(char* p, StrPair* pair, int* curLineNumPtr);
};

class __attribute__((visibility("hidden"))) XMLUnknown : public XMLNode {
public:
    explicit XMLUnknown(XMLDocument* doc);
    virtual XMLUnknown* ToUnknown();
    virtual const XMLUnknown* ToUnknown() const;
    virtual XMLNode* ShallowClone(XMLDocument* document) const;
    virtual bool ShallowEqual(const XMLNode* compare) const;
    virtual bool Accept(XMLVisitor* visitor) const;
    virtual ~XMLUnknown();
    // Stock _ZTV...10XMLUnknownE @0x69c148 (80B): slot 17 ParseDeep
    // is XMLUnknown::ParseDeep @0x34ba19 (declared-only).
    virtual char* ParseDeep(char* p, StrPair* pair, int* curLineNumPtr);
};

class __attribute__((visibility("hidden"))) XMLText : public XMLNode {
public:
    explicit XMLText(XMLDocument* doc);
    virtual XMLText* ToText();
    virtual const XMLText* ToText() const;
    virtual XMLNode* ShallowClone(XMLDocument* document) const;
    virtual bool ShallowEqual(const XMLNode* compare) const;
    virtual bool Accept(XMLVisitor* visitor) const;
    virtual ~XMLText();
    // Stock _ZTV...7XMLTextE @0x69c238 (80B): slot 17 ParseDeep is
    // XMLText::ParseDeep @0x34b511 (declared-only).
    virtual char* ParseDeep(char* p, StrPair* pair, int* curLineNumPtr);
public:
    bool CData() const;
private:
    bool _isCData; // +0x34 (after 0x34-byte XMLNode base)
#if __SIZEOF_POINTER__ == 4
    static_assert(sizeof(XMLNode) == 0x34, "XMLNode size (_isCData follows at +0x34)");
#endif
};

// _ZTVN12AlibabaCloud3OSS8tinyxml210XMLVisitorE (48B, .data.rel.ro):
// D1,D0, VisitEnter(XMLDocument&), VisitExit(XMLDocument&),
// VisitEnter(XMLElement&,const XMLAttribute*), VisitExit(XMLElement&),
// Visit(XMLDeclaration&), Visit(XMLText&), Visit(XMLComment&),
// Visit(XMLUnknown&) — return bool per tinyxml2 ABI.
class __attribute__((visibility("hidden"))) XMLVisitor {
public:
    XMLVisitor();
    virtual ~XMLVisitor();
    virtual bool VisitEnter(const XMLDocument& doc);
    virtual bool VisitExit(const XMLDocument& doc);
    virtual bool VisitEnter(const XMLElement& element, const XMLAttribute* attribute);
    virtual bool VisitExit(const XMLElement& element);
    virtual bool Visit(const XMLDeclaration& declaration);
    virtual bool Visit(const XMLText& text);
    virtual bool Visit(const XMLComment& comment);
    virtual bool Visit(const XMLUnknown& unknown);
};

template<class T, int INITIAL_SIZE>
class DynArray {
public:
    T* PushArr(int count);
private:
    T* _mem;
    T _pool[INITIAL_SIZE];
    int _allocated;
    int _size;
};

class __attribute__((visibility("hidden"))) XMLPrinter : public XMLVisitor {
public:
    void Print(const char* format, ...);
    void Putc(char ch);
    void Write(const char* data, size_t size);
    void Write(const char* data);
    void PushText(const char* text, bool cdata);
    void PushComment(const char* comment);
    void PushDeclaration(const char* value);
    void PushUnknown(const char* value);
    // Stock _ZTV...10XMLPrinterE @0x69c068 (60B): slots 0-1
    // ~XMLPrinter D1/D0 (WEAK HIDDEN), 2 VisitEnter(doc), 3
    // VisitExit(doc), 4 VisitEnter(element,attribute), 5
    // VisitExit(element), 6-9 Visit(decl/text/comment/unknown),
    // 10 CloseElement, 11 CompactMode, 12 PrintSpace. The dtor,
    // VisitExit(doc) and VisitEnter(element) overrides were missing
    // here (cf. lib_batch7_tinyxml2.cpp canonical decl); all are
    // declared-only in this TU (bodies in sibling -fPIC TUs), so
    // the external vtable carries the stock slots. Key function
    // stays the dtor (defined in lib_batch7), vtable not emitted here.
    virtual ~XMLPrinter();
    virtual void CloseElement(bool compactMode);
    virtual bool CompactMode(const XMLElement& element);
    virtual void PrintSpace(int depth);
    virtual bool VisitEnter(const XMLDocument& doc);
    virtual bool VisitExit(const XMLDocument& doc);
    virtual bool VisitEnter(const XMLElement& element, const XMLAttribute* attribute);
    virtual bool VisitExit(const XMLElement& element);
    virtual bool Visit(const XMLDeclaration& declaration);
    virtual bool Visit(const XMLText& text);
    virtual bool Visit(const XMLComment& comment);
    virtual bool Visit(const XMLUnknown& unknown);
private:
    // Canonical XMLPrinter head/tail (lib_batch7_tinyxml2.cpp /
    // lib_batch8_tinyxml2.cpp; upstream tinyxml2.h in
    // third_party/aliyun-oss-cpp-sdk/sdk/src/external/tinyxml2/):
    // _elementJustOpened +0x04 (SealElementIfJustOpened @0x34db2c
    // `ldrb/strb [this+4]`), _compactMode +0x4d (CompactMode
    // @0x34ea9c `ldrb [this+0x4d]`, verified live in lib_batch7).
    // Stock tail is the upstream tail shifted by one DynArray word
    // vs upstream tinyxml2.h (which misplaces _compactMode at
    // +0x51): _stack DynArray<const char*,10> @+0x08 (52B:
    // _mem/_pool[10]/_allocated/_size, ends +0x3c), then
    // _firstElement +0x3c, _fp +0x40, _depth +0x44, _textDepth
    // +0x48, _processEntities +0x4c, _compactMode +0x4d (ctor
    // strb [this,#77] @0x34d4ee in tinyxml2.cpp sibling TU).
    // _stack stays a trivial byte blob (not DynArray<...>): a
    // DynArray-typed member regressed CompactMode in lib_batch7
    // (ctor/dtor cleanup emission); no member here is accessed by
    // this TU's Visit*/Write/Print/Putc bodies (@0x34d598..) except
    // _fp/_buffer, so blob + typed tail preserves codegen.
    bool _elementJustOpened; // +0x04 (see lib_batch8_tinyxml2.cpp)
    uint8_t _stackPad05[0x08 - 0x05]; /* +0x05..0x07 align pad to _stack */
    uint8_t _stack[0x3c - 0x08]; /* +0x08..0x3b DynArray<const char*,10> blob (upstream) */
    bool _firstElement; // +0x3c
    uint8_t _pad3d[0x40 - 0x3d]; /* +0x3d..0x3f pad to _fp alignment */
    FILE* _fp; // +0x40 (ctor str [r3,#64] @0x34d4d2; Write/Putc ldr [r3,#64])
    int _depth; // +0x44
    int _textDepth; // +0x48
    bool _processEntities; // +0x4c
    bool _compactMode; // +0x4d (ctor strb [this,#77] @0x34d4ee)
    bool _entityFlag[64]; // +0x4e..0x8d (ctor loop clears [this+0x48+6+i] @0x34d50c, i.e. +0x4e+i)
    bool _restrictedEntityFlag[64]; // +0x8e..0xcd (ctor loop clears [this+0x88+6+i] @0x34d518, i.e. +0x8e+i)
    uint8_t _padCe[2]; /* +0xce..0xcf pad to _buffer alignment */
    DynArray<char, 20> _buffer; // +0xd0 (ctor DynArray<char,20> ctor @0x34f384 on this+0xd0; Write/Putc PushArr on this+0xd0)
#if __SIZEOF_POINTER__ == 4
    // Offset pins via cumulative sizeof (offsetof is ill-formed
    // inside/outside for private members of incomplete/polomorphic
    // types in GCC 4.9); sizes are the lib_batch7-verified layout.
    static_assert(sizeof(XMLVisitor) == 4, "XMLVisitor vptr only");
    static_assert(sizeof(_stack) == 0x34, "_stack DynArray<const char*,10> 52B");
    static_assert(sizeof(_entityFlag) == 64, "_entityFlag");
    static_assert(sizeof(_buffer) == 0x20, "_buffer DynArray<char,20> 32B");
#endif
};

// --- StrPair (original tinyxml2.cpp TU) ---
// ADDRESS: FIRMWAREEXE 0x00349fa4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPair10TransferToEPS2_
void AlibabaCloud::OSS::tinyxml2::StrPair::TransferTo(StrPair* other) {
    if (this == other) {
        return;
    }
    other->Reset();
    other->_flags = _flags;
    other->_start = _start;
    other->_end = _end;
    _flags = 0;
    _start = 0;
    _end = 0;
}

// ADDRESS: FIRMWAREEXE 0x00349ff0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27StrPair5ResetEv
void AlibabaCloud::OSS::tinyxml2::StrPair::Reset() {
    if (_flags & NEEDS_DELETE) {
        delete[] _start;
    }
    _flags = 0;
    _start = 0;
    _end = 0;
}

// --- XMLUtil ---
// ADDRESS: FIRMWAREEXE 0x0034a79c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToStrEiPci
void AlibabaCloud::OSS::tinyxml2::XMLUtil::ToStr(int v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%d", v);
}

// ADDRESS: FIRMWAREEXE 0x0034a7c0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToStrEjPci
void AlibabaCloud::OSS::tinyxml2::XMLUtil::ToStr(unsigned v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%u", v);
}

/* Stock writeBoolTrue/False are GLOBAL HIDDEN (.symtab @0x6a0ed8/0x6a0edc,
 * 4B OBJECT sec25): hidden visibility lets -fPIC emit the direct
 * GOT-relative loads in ToStr(bool) @0x34a7e4 instead of GOT32 indexed
 * loads (72B vs stock 64B). Definitions stay here; storage is audited
 * by firmwareexe-data-and-globals. */
__attribute__((visibility("hidden"))) const char* AlibabaCloud::OSS::tinyxml2::XMLUtil::writeBoolTrue = "true";
__attribute__((visibility("hidden"))) const char* AlibabaCloud::OSS::tinyxml2::XMLUtil::writeBoolFalse = "false";

// ADDRESS: FIRMWAREEXE 0x0034a7e4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToStrEbPci
void AlibabaCloud::OSS::tinyxml2::XMLUtil::ToStr(bool v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%s", v ? writeBoolTrue : writeBoolFalse);
}

// ADDRESS: FIRMWAREEXE 0x0034a824
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToStrEfPci
void AlibabaCloud::OSS::tinyxml2::XMLUtil::ToStr(float v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%.8g", v);
}

// ADDRESS: FIRMWAREEXE 0x0034a858
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToStrEdPci
void AlibabaCloud::OSS::tinyxml2::XMLUtil::ToStr(double v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%.17g", v);
}

// ADDRESS: FIRMWAREEXE 0x0034a888
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToStrExPci
void AlibabaCloud::OSS::tinyxml2::XMLUtil::ToStr(int64_t v, char* buffer, int bufferSize) {
    snprintf(buffer, bufferSize, "%lld", static_cast<long long>(v));
}

// ADDRESS: FIRMWAREEXE 0x0034a8b8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil5ToIntEPKcPi
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::ToInt(const char* str, int* value) {
    if (sscanf(str, "%d", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a8f4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil10ToUnsignedEPKcPj
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::ToUnsigned(const char* str, unsigned* value) {
    if (sscanf(str, "%u", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a930
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil6ToBoolEPKcPb
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::ToBool(const char* str, bool* value) {
    int ival = 0;
    if (ToInt(str, &ival)) {
        *value = (ival == 0) ? false : true;
        return true;
    }
    if (StringEqual(str, "true", INT_MAX)) {
        *value = true;
        return true;
    } else if (StringEqual(str, "false", INT_MAX)) {
        *value = false;
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a9b8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil7ToFloatEPKcPf
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::ToFloat(const char* str, float* value) {
    if (sscanf(str, "%f", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034a9f4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil8ToDoubleEPKcPd
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::ToDouble(const char* str, double* value) {
    if (sscanf(str, "%lf", value) == 1) {
        return true;
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0034aa30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLUtil7ToInt64EPKcPx
bool AlibabaCloud::OSS::tinyxml2::XMLUtil::ToInt64(const char* str, int64_t* value) {
    long long v = 0;
    if (sscanf(str, "%lld", &v) == 1) {
        *value = static_cast<int64_t>(v);
        return true;
    }
    return false;
}

// --- XMLComment ---
// ADDRESS: FIRMWAREEXE 0x0034b6a8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLCommentC1EPNS1_11XMLDocumentE
AlibabaCloud::OSS::tinyxml2::XMLComment::XMLComment(XMLDocument* doc) : XMLNode(doc) {}

// ADDRESS: FIRMWAREEXE 0x0034b6d4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLCommentD1Ev
AlibabaCloud::OSS::tinyxml2::XMLComment::~XMLComment() {}

// ADDRESS: FIRMWAREEXE 0x0034b728
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLComment9ParseDeepEPcPNS1_7StrPairEPi
char* AlibabaCloud::OSS::tinyxml2::XMLComment::ParseDeep(char* p, StrPair* pair, int* curLineNumPtr) {
    p = _value.ParseText(p, "-->", StrPair::COMMENT, curLineNumPtr);
    if (p == 0) {
        _document->SetError(XML_ERROR_PARSING_COMMENT, _parseLineNum, 0);
    }
    return p;
}

// --- XMLDeclaration ---
// ADDRESS: FIRMWAREEXE 0x0034b820
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml214XMLDeclarationC1EPNS1_11XMLDocumentE
AlibabaCloud::OSS::tinyxml2::XMLDeclaration::XMLDeclaration(XMLDocument* doc) : XMLNode(doc) {}

// ADDRESS: FIRMWAREEXE 0x0034b84c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml214XMLDeclarationD1Ev
AlibabaCloud::OSS::tinyxml2::XMLDeclaration::~XMLDeclaration() {}

// ADDRESS: FIRMWAREEXE 0x0034b8a0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml214XMLDeclaration9ParseDeepEPcPNS1_7StrPairEPi
char* AlibabaCloud::OSS::tinyxml2::XMLDeclaration::ParseDeep(char* p, StrPair* pair, int* curLineNumPtr) {
    p = _value.ParseText(p, "?>", StrPair::NEEDS_NEWLINE_NORMALIZATION, curLineNumPtr);
    if (p == 0) {
        _document->SetError(XML_ERROR_PARSING_DECLARATION, _parseLineNum, 0);
    }
    return p;
}

// --- XMLUnknown ---
// ADDRESS: FIRMWAREEXE 0x0034b998
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLUnknownC1EPNS1_11XMLDocumentE
AlibabaCloud::OSS::tinyxml2::XMLUnknown::XMLUnknown(XMLDocument* doc) : XMLNode(doc) {}

// ADDRESS: FIRMWAREEXE 0x0034b9c4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLUnknownD1Ev
AlibabaCloud::OSS::tinyxml2::XMLUnknown::~XMLUnknown() {}

// ADDRESS: FIRMWAREEXE 0x0034ba18
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLUnknown9ParseDeepEPcPNS1_7StrPairEPi
char* AlibabaCloud::OSS::tinyxml2::XMLUnknown::ParseDeep(char* p, StrPair* pair, int* curLineNumPtr) {
    p = _value.ParseText(p, ">", StrPair::NEEDS_NEWLINE_NORMALIZATION, curLineNumPtr);
    if (p == 0) {
        _document->SetError(XML_ERROR_PARSING_UNKNOWN, _parseLineNum, 0);
    }
    return p;
}

// --- XMLPrinter ---
// ADDRESS: FIRMWAREEXE 0x0034d598
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5PrintEPKcz
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::Print(const char* format, ...) {
    va_list va;
    va_start(va, format);
    if (_fp) {
        vfprintf(_fp, format, va);
    } else {
        const int len = TIXML_VSCPRINTF(format, va);
        va_end(va);
        va_start(va, format);
        char* p = _buffer.PushArr(len) - 1;
        vsnprintf(p, len + 1, format, va);
    }
    va_end(va);
}

// ADDRESS: FIRMWAREEXE 0x0034d600
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5WriteEPKcj
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::Write(const char* data, size_t size) {
    if (_fp) {
        fwrite(data, sizeof(char), size, _fp);
    } else {
        char* p = _buffer.PushArr(static_cast<int>(size)) - 1;
        memcpy(p, data, size);
        p[size] = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0034d654
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter4PutcEc
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::Putc(char ch) {
    if (_fp) {
        fputc(ch, _fp);
    } else {
        char* p = _buffer.PushArr(sizeof(char)) - 1;
        p[0] = ch;
        p[1] = 0;
    }
}

// --- XMLPrinter (Write(const char*) overload) ---
// ADDRESS: FIRMWAREEXE 0x0034eab8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5WriteEPKc
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::Write(const char* data) {
    Write(data, strlen(data));
}

// ADDRESS: FIRMWAREEXE 0x0034df70
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5VisitERKNS1_7XMLTextE
bool AlibabaCloud::OSS::tinyxml2::XMLPrinter::Visit(const XMLText& text) {
    PushText(text.Value(), text.CData());
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034dfa0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5VisitERKNS1_10XMLCommentE
bool AlibabaCloud::OSS::tinyxml2::XMLPrinter::Visit(const XMLComment& comment) {
    PushComment(comment.Value());
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034dfc8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5VisitERKNS1_14XMLDeclarationE
bool AlibabaCloud::OSS::tinyxml2::XMLPrinter::Visit(const XMLDeclaration& declaration) {
    PushDeclaration(declaration.Value());
    return true;
}

// ADDRESS: FIRMWAREEXE 0x0034dff0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter5VisitERKNS1_10XMLUnknownE
bool AlibabaCloud::OSS::tinyxml2::XMLPrinter::Visit(const XMLUnknown& unknown) {
    PushUnknown(unknown.Value());
    return true;
}

// --- XMLVisitor ---
// ADDRESS: FIRMWAREEXE 0x0034e130
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitorD1Ev
AlibabaCloud::OSS::tinyxml2::XMLVisitor::~XMLVisitor() {}

// --- XMLVisitor (ctor) ---
// ADDRESS: FIRMWAREEXE 0x0034eadc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLVisitorC1Ev
AlibabaCloud::OSS::tinyxml2::XMLVisitor::XMLVisitor() {}

// --- XMLText ---
// ADDRESS: FIRMWAREEXE 0x0034e570
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLTextC1EPNS1_11XMLDocumentE
AlibabaCloud::OSS::tinyxml2::XMLText::XMLText(XMLDocument* doc) : XMLNode(doc), _isCData(false) {}

// ADDRESS: FIRMWAREEXE 0x0034e5a4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27XMLTextD1Ev
AlibabaCloud::OSS::tinyxml2::XMLText::~XMLText() {}

// --- LongFitsIntoSizeTMinusOne<true> ---
// ADDRESS: FIRMWAREEXE 0x0034f1dc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml225LongFitsIntoSizeTMinusOneILb1EE4FitsEm
template<> bool AlibabaCloud::OSS::tinyxml2::LongFitsIntoSizeTMinusOne<true>::Fits(unsigned long value) {
    return value < static_cast<size_t>(-1);
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
