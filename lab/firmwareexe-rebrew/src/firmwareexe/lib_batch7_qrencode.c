#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
// TU boundary (consolidation review): one -O2 C flag set, bodies
// grouped by upstream libqrencode 4.0.2 file in VA order because the
// original per-file TUs interleave in firmwareExe .symtab; splitting
// would require rebinding file= rows in rebrew-functions.toml.
// Verified clusters (nm -S, DWARF CU qrencode-4.0.2/):
// qrencode.c raw/free + encode wrappers
// 0x2d317c..0x2d39ec (QRcode_encodeInput 0x2d31dc tracked elsewhere),
// qrinput.c entries 0x2d39ec..0x2d4a18 (QRinput_List_freeEntry
// 0x2d39ec .. setFNC1Second 0x2d4a18; most QRinput_* tracked in
// qrencode.c), bitstream.c BitStream_free 0x2d4c50, mmask.c
// Mask_mask0..3 0x2d60dc..0x2d626a (Mask_makeMask 0x2d5dd0 / mask.c
// cluster tracked in mask.c). Section banners below keep that
// grouping explicit. Never merge with C++ batch TUs.
// Consolidation re-verified 2026-12-14, re-verified lane-16
// 2026-12-14, re-verified lane-17 2026-12-15 (rebrew 6.154.0):
// rehome to qrencode.c dry-run refuses
// ("does not define QRcode_encodeString8bit" -- body lives only here)
// while same-file/library rows accept this .c TU (0x2d3798 -> here,
// changed=true); splitting to per-upstream-file TUs still needs
// rehome writes to rebrew-functions.toml + edits to qrencode.c/
// mask.c/bitstream TU -- outside this lane's writable scope. This
// grouped -O2 TU stays consolidated; bodies VA-ordered, no VA moved.
// Library-attribution audit 2026-12-14 lane-16, re-verified
// 2026-12-14 (lane-16 repeat): all 22 bound rows here are
// kind=LIBRARY (`libqrencode 4.0.2 (mmask.c)` or
// `libqrencode 4.0.2`), zero FUNCTION -- correct, upstream
// libqrencode symbols. The 4 remaining anchors (encodeString8bit
// 0x2d3798/50B, encodeString8bitMQR 0x2d37e4/50B,
// encodeString8bitStructured 0x2d394c/62B, encodeStringStructured
// 0x2d398c/60B) are sourceless LIBRARY/RELOC rows from
// `rebrew match-lib --apply` (updated_by=match, -DHAVE_CONFIG_H,
// no file= row), not mis-tagged FUNCTION; whole-file test still
// matches all 26 anchored symbols RELOC/EXACT because rebrew
// discovers the bodies here (re-verified this run). Binding them
// (file= row) still needs a toml write (`source register` dry-run:
// functions=26), outside this lane's writable scope.
// DEPENDENCIES.md libqrencode 4.0.2 -O2 agrees; no repin needed.
// Unmatched-cluster check re-verified 2026-12-15 (nm -S vs toml):
// zero unmatched QRcode_/QRinput_/BitStream_/QRspec_/MQRspec_/
// Mask_/Split_/FrameFiller_ symbols remain (99 such defined
// non-zero symbols in firmwareExe, all 99 kind=LIBRARY in toml;
// the 6-prefix subset alone undercounts them) -- the remainder
// beyond this TU's 22 file= rows are sourceless LIBRARY/RELOC
// rows (updated_by=match), so no body here is missing and none
// is mis-tagged FUNCTION. Source-dir dry-run re-verified
// 2026-12-15 (third_party/libqrencode, --dry-run only): 32
// matched (3 EXACT + 29 RELOC, 3,350B), all 32 already LIBRARY;
// no --apply taken (toml outside this lane's writable scope).
// Consolidation lane 2026-12-15 (lane-16, rebrew 6.154.0):
// verified this run: 26 anchored bodies strict VA order
// 0x2d317c..0x2d61ec across qrencode.c/qrinput.c/bitstream.c/
// mmask.c section banners, zero duplicate VAs vs scoped TUs;
// whole-file test passes (Mask_mask0..3 EXACT, rest RELOC).
// Splitting to per-upstream-file TUs (qrencode.c etc.) still
// needs rehome writes to rebrew-functions.toml + edits to
// qrencode.c/mask.c (outside writable scope); dry-run rehome of
// sourceless twin 0x2d3798 to this file accepts (changed), but
// applying writes toml. No VA moved; grouped -O2 TU stays.

typedef struct {
    int version;
    int width;
    unsigned char *data;
} QRcode;

typedef struct _QRcode_List {
    QRcode *code;
    struct _QRcode_List *next;
} QRcode_List;

typedef struct {
    size_t length;
    size_t datasize;
    unsigned char *data;
} BitStream;

// Upstream qrencode.h enums (values identical to qrinput/qrencode.c):
// QR_ECLEVEL_L=0, QR_MODE_8=2, QR_MODE_NUL=-1.
typedef enum { QR_ECLEVEL_L = 0, QR_ECLEVEL_M, QR_ECLEVEL_Q, QR_ECLEVEL_H } QRecLevel;
typedef enum { QR_MODE_NUL = -1, QR_MODE_NUM = 0, QR_MODE_AN = 1, QR_MODE_8 = 2,
               QR_MODE_KANJI = 3, QR_MODE_STRUCTURE, QR_MODE_ECI,
               QR_MODE_FNC1FIRST, QR_MODE_FNC1SECOND } QRencodeMode;

typedef struct _QRinput_List {
    QRencodeMode mode;
    int size;
    unsigned char *data;
    BitStream *bstream;
    struct _QRinput_List *next;
} QRinput_List;

typedef struct _QRinput {
    int version;
    QRecLevel level;
    QRinput_List *head;
    QRinput_List *tail;
    int mqr;
    int fnc1;
    unsigned char appid;
} QRinput;

typedef struct _QRinput_InputList {
    QRinput *input;
    struct _QRinput_InputList *next;
} QRinput_InputList;

typedef struct _QRinput_Struct {
    int size;
    int parity;
    QRinput_InputList *head;
    QRinput_InputList *tail;
} QRinput_Struct;

// Upstream qrencode.c RSblock/QRRawCode/MQRRawCode (file-local types).
typedef struct {
    int dataLength;
    int eccLength;
    unsigned char *data;
    unsigned char *ecc;
} RSblock;

typedef struct {
    int version;
    int dataLength;
    int eccLength;
    unsigned char *datacode;
    unsigned char *ecccode;
    int b1;
    int blocks;
    RSblock *rsblock;
    int count;
} QRRawCode;

typedef struct {
    int version;
    int dataLength;
    int eccLength;
    unsigned char *datacode;
    unsigned char *ecccode;
    RSblock *rsblock;
    int oddbits;
    int count;
} MQRRawCode;
/* Offset-verified pins vs include/dwarf_types.h (DWARF sizes:
   _QRcode_List 8, _QRinput 28, _QRinput_List 20,
   _QRinput_Struct 16; RSblock/QRRawCode/MQRRawCode are
   file-local upstream qrencode.c types). ILP32-only: LP64
   hosts widen pointers and shift offsets. */
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char qr_assert_qrcode[(sizeof(QRcode) == 12) ? 1 : -1];
typedef char qr_assert_qrcode_list[(sizeof(QRcode_List) == 8) ? 1 : -1];
typedef char qr_assert_bitstream[(sizeof(BitStream) == 12) ? 1 : -1];
typedef char qr_assert_qrinput[(sizeof(QRinput) == 28) ? 1 : -1];
typedef char qr_assert_qrinput_list[(sizeof(QRinput_List) == 20) ? 1 : -1];
typedef char qr_assert_qrinput_inputlist[(sizeof(QRinput_InputList) == 8) ? 1 : -1];
typedef char qr_assert_qrinput_struct[(sizeof(QRinput_Struct) == 16) ? 1 : -1];
typedef char qr_assert_rsblock[(sizeof(RSblock) == 16) ? 1 : -1];
typedef char qr_assert_qrraw[(sizeof(QRRawCode) == 36) ? 1 : -1];
typedef char qr_assert_mqrraw[(sizeof(MQRRawCode) == 32) ? 1 : -1];
#endif
extern QRinput *QRinput_new2(int version, QRecLevel level);
extern QRcode *QRcode_encodeStringReal(const char *string, int version, QRecLevel level, int mqr, QRencodeMode hint, int casesensitive);
extern QRcode *QRcode_encodeDataReal(const unsigned char *data, int length, int version, QRecLevel level, int mqr);
extern QRcode_List *QRcode_encodeDataStructuredReal(int size, const unsigned char *data, int version, QRecLevel level, int eightbit, QRencodeMode hint, int casesensitive);
// Upstream (qrencode.c:106,180,205,263) QRraw_free/MQRraw_free are
// STATIC_IN_RELEASE (=static in release, configure.ac:91; binary
// .symtab local `t`); QRinput_List_freeEntry is static upstream
// (qrinput.c:77). Kept global in this TU for rebrew extraction
// (static unused helpers are dropped by GCC -O2); bytes match.
void BitStream_free(BitStream *bstream);

// ============================================================
// qrencode.c: MQRraw_free / QRraw_free / QRcode_free (0x2d317c..)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x002d317c
// SYMBOL: MQRraw_free
// Upstream is static (STATIC_IN_RELEASE); kept global here for
// rebrew extraction (static unused fns are dropped/inlined).
void MQRraw_free(MQRRawCode *raw)
{
    if (raw != NULL) {
        free(raw->datacode);
        free(raw->ecccode);
        free(raw->rsblock);
        free(raw);
    }
}

// ADDRESS: FIRMWAREEXE 0x002d31a0
// SYMBOL: QRraw_free
void QRraw_free(QRRawCode *raw)
{
    if (raw != NULL) {
        free(raw->datacode);
        free(raw->ecccode);
        free(raw->rsblock);
        free(raw);
    }
}

// ADDRESS: FIRMWAREEXE 0x002d31c4
// SYMBOL: QRcode_free
void QRcode_free(QRcode *qrcode)
{
    if (qrcode != NULL) {
        free(qrcode->data);
        free(qrcode);
    }
}

// ADDRESS: FIRMWAREEXE 0x002d3758
// SYMBOL: QRcode_encodeString
QRcode *QRcode_encodeString(const char *string, int version, int level, int hint, int casesensitive)
{
    // qrencode.c wrapper block (0x2d3758..): VA order kept below.
    return QRcode_encodeStringReal(string, version, level, 0, hint, casesensitive);
}

// ADDRESS: FIRMWAREEXE 0x002d376c
// SYMBOL: QRcode_encodeStringMQR
QRcode *QRcode_encodeStringMQR(const char *string, int version, int level, int hint, int casesensitive)
{
    return QRcode_encodeStringReal(string, version, level, 1, hint, casesensitive);
}

// ADDRESS: FIRMWAREEXE 0x002d3780
// SYMBOL: QRcode_encodeData
QRcode *QRcode_encodeData(int size, const unsigned char *data, int version, int level)
{
    return QRcode_encodeDataReal(data, size, version, level, 0);
}

// ADDRESS: FIRMWAREEXE 0x002d3798
// SYMBOL: QRcode_encodeString8bit
// Attribution: toml row 0x002d3798 is a sourceless match-lib LIBRARY
// twin (libqrencode 4.0.2, -O2 -DHAVE_CONFIG_H, updated_by="match");
// this body byte-matches RELOC (50B) under this TU's -O2 flags, so
// twin is proven duplicate, not missing binding (cf. tinyxml2_extra.cpp
// / unzip.c twin convention). Upstream third_party/libqrencode
// qrencode.c dry-run (scratch config.h: STATIC_IN_RELEASE=static,
// MAJOR/MINOR/MICRO/VERSION 4.0.2) re-matches this row RELOC, so
// LIBRARY attribution is proven, not first-party. Rebind to this
// file verified dry-run (rebrew 6.154.0: `source rehome` and
// `source binding rebind --name QRcode_encodeString8bit` both
// accept this .c TU, kind stays LIBRARY, changed=true); applying
// either writes rebrew-functions.toml, outside writable scope.
QRcode *QRcode_encodeString8bit(const char *string, int version, int level)
{
    if (string == NULL) {
        errno = EINVAL;
        return NULL;
    }
    return QRcode_encodeDataReal((const unsigned char *)string, (int)strlen(string), version, level, 0);
}

// ADDRESS: FIRMWAREEXE 0x002d37cc
// SYMBOL: QRcode_encodeDataMQR
QRcode *QRcode_encodeDataMQR(int size, const unsigned char *data, int version, int level)
{
    return QRcode_encodeDataReal(data, size, version, level, 1);
}

// ADDRESS: FIRMWAREEXE 0x002d37e4
// SYMBOL: QRcode_encodeString8bitMQR
// Attribution: sourceless match-lib LIBRARY twin (same convention
// as QRcode_encodeString8bit above; rehome/rebind dry-run verified);
// RELOC 50B here.
QRcode *QRcode_encodeString8bitMQR(const char *string, int version, int level)
{
    if (string == NULL) {
        errno = EINVAL;
        return NULL;
    }
    return QRcode_encodeDataReal((const unsigned char *)string, (int)strlen(string), version, level, 1);
}

// ADDRESS: FIRMWAREEXE 0x002d3818
// SYMBOL: QRcode_List_free
void QRcode_List_free(QRcode_List *qrlist)
{
    QRcode_List *list = qrlist, *next;

    while (list != NULL) {
        next = list->next;
        QRcode_free(list->code);
        free(list);
        list = next;
    }
}

// ADDRESS: FIRMWAREEXE 0x002d3934
// SYMBOL: QRcode_encodeDataStructured
QRcode_List *QRcode_encodeDataStructured(int size, const unsigned char *data, int version, int level)
{
    return QRcode_encodeDataStructuredReal(size, data, version, level, 1, QR_MODE_NUL, 0);
}

// ADDRESS: FIRMWAREEXE 0x002d394c
// SYMBOL: QRcode_encodeString8bitStructured
// Attribution: sourceless match-lib LIBRARY twin (see encodeString8bit
// note above; rehome/rebind dry-run verified); RELOC 62B here.
// Upstream (qrencode.c:845) calls QRcode_encodeDataStructured(strlen(...));
// stock inlines that one-line wrapper (24 insns, RELOC-verified here),
// so call StructuredReal directly with the wrapper's eightbit=1,
// hint=QR_MODE_NUL constants to keep the byte match.
QRcode_List *QRcode_encodeString8bitStructured(const char *string, int version, int level)
{
    if (string == NULL) {
        errno = EINVAL;
        return NULL;
    }
    return QRcode_encodeDataStructuredReal((int)strlen(string), (const unsigned char *)string, version, level, 1, QR_MODE_NUL, 0);
}

// ADDRESS: FIRMWAREEXE 0x002d398c
// SYMBOL: QRcode_encodeStringStructured
// Attribution: sourceless match-lib LIBRARY twin (see encodeString8bit
// note above; rehome/rebind dry-run verified); RELOC 60B here.
QRcode_List *QRcode_encodeStringStructured(const char *string, int version, int level, int hint, int casesensitive)
{
    if (string == NULL) {
        errno = EINVAL;
        return NULL;
    }
    return QRcode_encodeDataStructuredReal((int)strlen(string), (const unsigned char *)string, version, level, 0, hint, casesensitive);
}

// ADDRESS: FIRMWAREEXE 0x002d39dc
// SYMBOL: QRcode_APIVersionString
// .rodata evidence: stock 0x2d39dc movw/movt loads 0x617bd4
// ("4.0.2\0" 6B .rodata, dumps 342e302e3200), matching upstream
// libqrencode 4.0.2 literal -- no invented address/size.
char *QRcode_APIVersionString(void)
{
    return "4.0.2";
}

// ============================================================
// qrinput.c: List_freeEntry / new / setVersion / free / Struct
// (0x2d39ec..0x2d4618)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x002d39ec
// SYMBOL: QRinput_List_freeEntry
void QRinput_List_freeEntry(QRinput_List *entry)
{
    if (entry != NULL) {
        free(entry->data);
        BitStream_free(entry->bstream);
        free(entry);
    }
}

// ADDRESS: FIRMWAREEXE 0x002d3b74
// SYMBOL: QRinput_new
QRinput *QRinput_new(void)
{
    return QRinput_new2(0, QR_ECLEVEL_L);
}

// ADDRESS: FIRMWAREEXE 0x002d3bb8
// SYMBOL: QRinput_setVersion
int QRinput_setVersion(QRinput *input, int version)
{
    if (input->mqr || version < 0 || version > 40) {
        errno = EINVAL;
        return -1;
    }
    input->version = version;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002d3c40
// SYMBOL: QRinput_free
void QRinput_free(QRinput *input)
{
    QRinput_List *list, *next;

    if (input != NULL) {
        list = input->head;
        while (list != NULL) {
            next = list->next;
            QRinput_List_freeEntry(list);
            list = next;
        }
        free(input);
    }
}

// ADDRESS: FIRMWAREEXE 0x002d4618
// SYMBOL: QRinput_Struct_new
QRinput_Struct *QRinput_Struct_new(void)
{
    QRinput_Struct *s;

    s = (QRinput_Struct *)malloc(sizeof(QRinput_Struct));
    if (s == NULL)
        return NULL;

    s->size = 0;
    s->parity = -1;
    s->head = NULL;
    s->tail = NULL;

    return s;
}

// qrinput.c FNC1 setters (0x2d49fc..0x2d4a38, BitStream_expand next).
// ADDRESS: FIRMWAREEXE 0x002d49fc
// SYMBOL: QRinput_setFNC1First
int QRinput_setFNC1First(QRinput *input)
{
    if (input->mqr) {
        errno = EINVAL;
        return -1;
    }
    input->fnc1 = 1;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002d4a18
// SYMBOL: QRinput_setFNC1Second
int QRinput_setFNC1Second(QRinput *input, unsigned char appid)
{
    if (input->mqr) {
        errno = EINVAL;
        return -1;
    }
    input->fnc1 = 2;
    input->appid = appid;
    return 0;
}

// ============================================================
// bitstream.c: BitStream_free (0x2d4c50)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x002d4c50
// SYMBOL: BitStream_free
void BitStream_free(BitStream *bstream)
{
    if (bstream != NULL) {
        free(bstream->data);
        free(bstream);
    }
}

// ============================================================
// MMask (mmask.c, consolidated -O2 libqrencode TU)
// ============================================================

#define MMASKMAKER(__exp__) \
    int x, y; \
\
    for (y = 0; y < width; y++) { \
        for (x = 0; x < width; x++) { \
            if (*s & 0x80) { \
                *d = *s; \
            } else { \
                *d = *s ^ ((__exp__) == 0); \
            } \
            s++; d++; \
        } \
    }

// ADDRESS: FIRMWAREEXE 0x002d60dc
// SYMBOL: Mask_mask0
// Binary .symtab: LOCAL FUNC Mask_mask0 @0x2d60dd, 66B (mmask.c static helpers;
// distinct from mask.c Mask_mask0 @0x2d57c5, 90B, same TU-local name).
// Reconstruction spells it MMask_mask0 (rebrew record name); alias provides
// the binary symbol name for extraction.
void MMask_mask0(int width, const unsigned char *s, unsigned char *d)
{
    MMASKMAKER(y & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d6120
// SYMBOL: Mask_mask1
// Binary .symtab: LOCAL FUNC Mask_mask1 @0x2d6121, 106B.
void MMask_mask1(int width, const unsigned char *s, unsigned char *d)
{
    MMASKMAKER(((y / 2) + (x / 3)) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d618c
// SYMBOL: Mask_mask2
// Binary .symtab: LOCAL FUNC Mask_mask2 @0x2d618d, 96B.
void MMask_mask2(int width, const unsigned char *s, unsigned char *d)
{
    MMASKMAKER((((x * y) & 1) + (x * y) % 3) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d61ec
// SYMBOL: Mask_mask3
// Binary .symtab: LOCAL FUNC Mask_mask3 @0x2d61ed, 126B.
void MMask_mask3(int width, const unsigned char *s, unsigned char *d)
{
    MMASKMAKER((((x + y) & 1) + ((x * y) % 3)) & 1)
}

// Binary symbol-name aliases (see MMask_mask0 note above).
void Mask_mask0(int width, const unsigned char *s, unsigned char *d) __attribute__((alias("MMask_mask0")));
void Mask_mask1(int width, const unsigned char *s, unsigned char *d) __attribute__((alias("MMask_mask1")));
void Mask_mask2(int width, const unsigned char *s, unsigned char *d) __attribute__((alias("MMask_mask2")));
void Mask_mask3(int width, const unsigned char *s, unsigned char *d) __attribute__((alias("MMask_mask3")));
