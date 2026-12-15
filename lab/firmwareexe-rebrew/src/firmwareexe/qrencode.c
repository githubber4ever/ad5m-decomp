// libqrencode 4.0.2 TU (consolidated subset, re-verified 2026-12-15:
// rebrew --no-promote per-file pass 12 EXACT; consolidate plan for
// qrencode.c/qrinput.c re-run same day, 0 conflicts): FrameFiller_next
// and QRcode_List_size/APIVersion/clearCache (upstream qrencode.c)
// plus QRinput getters/estimators/Struct_setParity (upstream
// qrinput.c) in VA order (0x002d30cc-0x002d4634), all 12 VAs unique
// across src/firmwareexe, 12 toml rows LIBRARY/EXACT bound here, one
// -O2 C family (project default; no per-row cflags). Remaining
// qrencode.c/qrinput.c functions live in lib_batch7_qrencode.c
// (14 qrencode.c RELOC + 7 qrinput.c RELOC movable per plan, plus
// 4 qrencode.c RELOC rows with symbol only and no file= binding, and
// 28 sourceless LIBRARY rows with no source binding at all). Do not
// merge -O0 TUs here. Bodies stay put, VA-ordered: folding the
// lib_batch7 bodies (or splitting the 8 qrinput getters below into
// a qrinput.c target) would need a per-VA `rebrew source rehome`
// (never hand-edited toml) plus moving bodies to out-of-scope
// targets -- not done from this file alone. STT_FILE re-verified
// 2026-12-15 via tools/cpp_elf_import.py tus (qrencode.c 23/23,
// qrinput.c 33/33).
// Class/TU sections inside this file (consolidate plan re-run
// 2026-12-15, 0 conflicts): qrencode.c bodies
// 0x002d30cc,0x002d3834,0x002d39c8,0x002d39e8 (STT_FILE qrencode.c)
// and qrinput.c bodies 0x002d3b28..0x002d4634 (8 bodies, STT_FILE
// qrinput.c; movable per plan: 7 more in lib_batch7_qrencode.c to
// qrinput.c, 14 qrencode.c RELOC there to qrencode.c -- targets
// out of scope here, bodies stay grouped by banner below).
// Both sections share one -O2 LIBRARY/EXACT cflags family
// (toml verification cflags identical for all 12 rows); never
// merge -O0 or C++ TUs into this file.
#include <stddef.h>

// Canonical upstream libqrencode 4.0.2 QRcode (qrencode.h), same
// spelling as sibling lib_batch7_qrencode.c; only QRcode* is touched
// by this TU (QRcode_List::code traverse), so the full definition is
// pointer-sized here and changes no codegen.
typedef struct {
    int version;
    int width;
    unsigned char *data;
} QRcode;

typedef struct _QRcode_List {
    QRcode *code;
    struct _QRcode_List *next;
} QRcode_List;

typedef enum {
    QR_MODE_NUL = -1,
    QR_MODE_NUM = 0,
    QR_MODE_AN,
    QR_MODE_8,
    QR_MODE_KANJI,
    QR_MODE_STRUCTURE,
    QR_MODE_ECI,
    QR_MODE_FNC1FIRST,
    QR_MODE_FNC1SECOND,
} QRencodeMode;

typedef enum {
    QR_ECLEVEL_L = 0,
    QR_ECLEVEL_M,
    QR_ECLEVEL_Q,
    QR_ECLEVEL_H
} QRecLevel;

// Canonical node types per sibling lib_batch7_qrencode.c (upstream
// qrinput.c: BitStream/QRinput_List/QRinput_InputList). Only head/tail
// pointer slots are touched by this TU (getVersion/
// getErrorCorrectionLevel read version/level; Struct_setParity writes
// parity); BitStream* is pointer-sized like the former void* here.
typedef struct {
    size_t length;
    size_t datasize;
    unsigned char *data;
} BitStream;

typedef struct _QRinput_List {
    QRencodeMode mode;
    int size;
    unsigned char *data;
    BitStream *bstream;
    struct _QRinput_List *next;
} QRinput_List;

typedef struct _QRinput_InputList {
    struct _QRinput *input;
    struct _QRinput_InputList *next;
} QRinput_InputList;

typedef struct _QRinput {
    int version;
    QRecLevel level;
    QRinput_List *head;
    QRinput_List *tail;
    int mqr;
    int fnc1;
    unsigned char appid;
} QRinput;

typedef struct _QRinput_Struct {
    int size;
    int parity;
    QRinput_InputList *head;
    QRinput_InputList *tail;
} QRinput_Struct;

typedef struct {
    int width;
    unsigned char *frame;
    int x, y;
    int dir;
    int bit;
    int mqr;
} FrameFiller;

// Offset/size pins vs sibling lib_batch7_qrencode.c spellings
// (ARM32: QRcode 12B, QRinput_Struct 16B, FrameFiller 28B).
// ILP32-only, guarded like lib_batch7_qrencode.c: LP64 hosts widen
// pointers and shift offsets, so unconditional pins break host syntax.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char QRcode_size_12[(sizeof(QRcode) == 12) ? 1 : -1];
typedef char QRinput_Struct_size_16[(sizeof(QRinput_Struct) == 16) ? 1 : -1];
typedef char FrameFiller_size_28[(sizeof(FrameFiller) == 28) ? 1 : -1];
typedef char FrameFiller_bit_at_0x14[(offsetof(FrameFiller, bit) == 0x14) ? 1 : -1];
typedef char QRinput_size_28[(sizeof(QRinput) == 28) ? 1 : -1];
typedef char QRinput_List_size_20[(sizeof(QRinput_List) == 20) ? 1 : -1];
#endif
// Audit pin 2026-12-14: sibling lib_batch7_qrencode.c spells identical
// QRcode/QRinput/FrameFiller layouts; QRinput getters in this TU read
// version+0/level+4 only, so pins are layout-only (no codegen change).
// .rodata lookup tables (qrspecCapacity 1148B, eccTable 1312B, etc.)
// belong to sibling qrencode.c TUs, not referenced by these getters.

// ============================================================
// qrencode.c (STT_FILE qrencode.c, 4 bodies here:
// 0x002d30cc..0x002d39e8; FrameFiller_next is upstream static,
// spelled external here only so rebrew binds the VA)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x002d30cc
// SYMBOL: FrameFiller_next
// Upstream libqrencode 4.0.2 spells this static; external here so
// rebrew binds the 0x002d30cc definition.
unsigned char *FrameFiller_next(FrameFiller *filler)
{
    unsigned char *p;
    int x, y, w;

    if (filler->bit == -1) {
        filler->bit = 0;
        return filler->frame + filler->y * filler->width + filler->x;
    }

    x = filler->x;
    y = filler->y;
    p = filler->frame;
    w = filler->width;

    if (filler->bit == 0) {
        x--;
        filler->bit++;
    } else {
        x++;
        y += filler->dir;
        filler->bit--;
    }

    if (filler->dir < 0) {
        if (y < 0) {
            y = 0;
            x -= 2;
            filler->dir = 1;
            if (!filler->mqr && x == 6) {
                x--;
                y = 9;
            }
        }
    } else {
        if (y == w) {
            y = w - 1;
            x -= 2;
            filler->dir = -1;
            if (!filler->mqr && x == 6) {
                x--;
                y -= 8;
            }
        }
    }
    if (x < 0 || y < 0) return NULL;

    filler->x = x;
    filler->y = y;

    if (p[y * w + x] & 0x80) {
        return FrameFiller_next(filler);
    }
    return &p[y * w + x];
}

// ADDRESS: FIRMWAREEXE 0x002d3834
// SYMBOL: QRcode_List_size
int QRcode_List_size(QRcode_List *qrlist)
{
    QRcode_List *list = qrlist;
    int size = 0;

    while (list != NULL) {
        size++;
        list = list->next;
    }

    return size;
}

// ADDRESS: FIRMWAREEXE 0x002d39c8
// SYMBOL: QRcode_APIVersion
void QRcode_APIVersion(int *major_version, int *minor_version, int *micro_version)
{
    if (major_version != NULL) {
        *major_version = 4;
    }
    if (minor_version != NULL) {
        *minor_version = 0;
    }
    if (micro_version != NULL) {
        *micro_version = 2;
    }
}

// ADDRESS: FIRMWAREEXE 0x002d39e8
// SYMBOL: QRcode_clearCache
void QRcode_clearCache(void)
{
    return;
}

// ============================================================
// qrinput.c (STT_FILE qrinput.c, 8 bodies here:
// 0x002d3b28..0x002d4634; getters/estimators/Struct_setParity --
// split to a qrinput.c target file needs per-VA rebrew rehome,
// out of scope, bodies stay under this banner)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x002d3b28
// SYMBOL: QRinput_isSplittableMode
int QRinput_isSplittableMode(QRencodeMode mode)
{
    return (mode >= QR_MODE_NUM && mode <= QR_MODE_KANJI);
}

// ADDRESS: FIRMWAREEXE 0x002d3bb4
// SYMBOL: QRinput_getVersion
int QRinput_getVersion(QRinput *input)
{
    return input->version;
}

// ADDRESS: FIRMWAREEXE 0x002d3bd8
// SYMBOL: QRinput_getErrorCorrectionLevel
QRecLevel QRinput_getErrorCorrectionLevel(QRinput *input)
{
    return input->level;
}

// ADDRESS: FIRMWAREEXE 0x002d3cf4
// SYMBOL: QRinput_estimateBitsModeNum
int QRinput_estimateBitsModeNum(int size)
{
    int w;
    int bits;

    w = size / 3;
    bits = w * 10;
    switch (size - w * 3) {
        case 1:
            bits += 4;
            break;
        case 2:
            bits += 7;
            break;
        default:
            break;
    }

    return bits;
}

// ADDRESS: FIRMWAREEXE 0x002d3d24
// SYMBOL: QRinput_estimateBitsModeAn
int QRinput_estimateBitsModeAn(int size)
{
    int w;
    int bits;

    w = size / 2;
    bits = w * 11;
    if (size & 1) {
        bits += 6;
    }

    return bits;
}

// ADDRESS: FIRMWAREEXE 0x002d3d3c
// SYMBOL: QRinput_estimateBitsMode8
int QRinput_estimateBitsMode8(int size)
{
    return size * 8;
}

// ADDRESS: FIRMWAREEXE 0x002d3d40
// SYMBOL: QRinput_estimateBitsModeKanji
int QRinput_estimateBitsModeKanji(int size)
{
    return (size / 2) * 13;
}

// ADDRESS: FIRMWAREEXE 0x002d4634
// SYMBOL: QRinput_Struct_setParity
void QRinput_Struct_setParity(QRinput_Struct *s, unsigned char parity)
{
    s->parity = parity;
}
