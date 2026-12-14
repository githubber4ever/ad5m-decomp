// TU boundary (consolidation review): single library TU
// (libqrencode 4.0.2 mask.c, third_party/libqrencode/mask.c),
// verified VA-contiguous in firmwareExe .symtab (nm -S):
// Mask_mask0..7 0x2d57c4..0x2d5a78, Mask_calcN1N3 0x2d5b04,
// Mask_evaluateSymbol 0x2d5b8c, Mask_writeFormatInformation
// 0x002d5d38, Mask_makeMask 0x002d5dd0, Mask_mask 0x002d5e24 --
// bodies below in VA order. Attribution: first 10 rows bound
// LIBRARY (file=mask.c, note "libqrencode 4.0.2 (mask.c)",
// -O2 verification cflags: 9 EXACT + Mask_evaluateSymbol RELOC);
// last 3 rows sourceless LIBRARY (kind=LIBRARY, no file=,
// note "libqrencode 4.0.2", match-lib cflags -O2 -DHAVE_CONFIG_H,
// all RELOC) -- `library bind-source --dry-run` clean for all 3
// under their `_Mask_*` spellings below (rebrew renames: stock
// toml name/symbol stay plain `Mask_*`; `_` avoids collision
// with the bound rows' symbols). Do not retag as FUNCTION.
// Already consolidated (stock libqrencode mask.c CU), do not merge
// with C++ batch TUs or lib_batch7_paho_mqtt.c. Local helpers
// Mask_calcN2/Mask_calcRunLengthH/V (inlined into
// Mask_evaluateSymbol @0x2d5b8c, no .symtab rows) and the
// 8-entry maskMakers table @0x6188c8 are part of this TU;
// the MQR twin table @0x618a7c (MMask_* @0x2d60dc..) is a
// separate CU and must not be bound here.

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

#define N1 (3)
#define N3 (40)

#define MASKMAKER(__exp__) \
    unsigned int x, y; \
    unsigned int b = 0; \
\
    for (y = 0; y < width; y++) { \
        for (x = 0; x < width; x++) { \
            if (*s & 0x80) { \
                *d = *s; \
            } else { \
                *d = *s ^ ((__exp__) == 0); \
            } \
            b += (*d & 1); \
            s++; d++; \
        } \
    } \
    return b;

// ADDRESS: FIRMWAREEXE 0x002d57c4
unsigned int Mask_mask0(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER((x + y) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d5820
unsigned int Mask_mask1(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER(y & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d5868
unsigned int Mask_mask2(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER(x % 3)
}

// ADDRESS: FIRMWAREEXE 0x002d58d0
unsigned int Mask_mask3(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER((x + y) % 3)
}

// ADDRESS: FIRMWAREEXE 0x002d5938
unsigned int Mask_mask4(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER(((y / 2) + (x / 3)) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d59a8
unsigned int Mask_mask5(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER(((x * y) & 1) + (x * y) % 3)
}

// ADDRESS: FIRMWAREEXE 0x002d5a14
unsigned int Mask_mask6(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER((((x * y) & 1) + (x * y) % 3) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d5a78
unsigned int Mask_mask7(unsigned int width, const unsigned char *s, unsigned char *d)
{
    MASKMAKER((((x * y) % 3) + ((x + y) & 1)) & 1)
}

// ADDRESS: FIRMWAREEXE 0x002d5b04
int Mask_calcN1N3(int length, int *runLength)
{
    int i;
    int demerit = 0;
    int fact;

    for (i = 0; i < length; i++) {
        if (runLength[i] >= 5) {
            demerit += N1 + (runLength[i] - 5);
        }
        if ((i & 1)) {
            if (i >= 3 && i < length - 2 && (runLength[i] % 3) == 0) {
                fact = runLength[i] / 3;
                if (runLength[i - 2] == fact &&
                    runLength[i - 1] == fact &&
                    runLength[i + 1] == fact &&
                    runLength[i + 2] == fact) {
                    if (i == 3 || runLength[i - 3] >= 4 * fact) {
                        demerit += N3;
                    } else if (i + 4 >= length || runLength[i + 3] >= 4 * fact) {
                        demerit += N3;
                    }
                }
            }
        }
    }

    return demerit;
}

/* Stock qrencode.h: enum QRecLevel (DWARF @0x7b8d typedef in mask.c CU;
 * QRspec_getFormatInfo decl @mask.h:144 takes (int, QRecLevel), returns
 * unsigned int). Second arg here is passed in r1 unchanged, so codegen
 * is identical; type only pins the ABI for callers. */
typedef enum { QR_ECLEVEL_L = 0, QR_ECLEVEL_M = 1, QR_ECLEVEL_Q = 2, QR_ECLEVEL_H = 3 } QRecLevel;
extern unsigned int QRspec_getFormatInfo(int mask, QRecLevel level);

#define N2 (3)
#define QRSPEC_WIDTH_MAX 177

static int Mask_calcN2(int width, unsigned char *frame)
{
    int x, y;
    unsigned char *p;
    unsigned char b22, w22;
    int demerit = 0;

    p = frame + width + 1;
    for (y = 1; y < width; y++) {
        for (x = 1; x < width; x++) {
            b22 = p[0] & p[-1] & p[-width] & p[-width - 1];
            w22 = p[0] | p[-1] | p[-width] | p[-width - 1];
            if ((b22 | (w22 ^ 1)) & 1) {
                demerit += N2;
            }
            p++;
        }
        p++;
    }

    return demerit;
}

static int Mask_calcRunLengthH(int width, unsigned char *frame, int *runLength)
{
    int head;
    int i;
    unsigned char prev;

    if (frame[0] & 1) {
        runLength[0] = -1;
        head = 1;
    } else {
        head = 0;
    }
    runLength[head] = 1;
    prev = frame[0];

    for (i = 1; i < width; i++) {
        if ((frame[i] ^ prev) & 1) {
            head++;
            runLength[head] = 1;
            prev = frame[i];
        } else {
            runLength[head]++;
        }
    }

    return head + 1;
}

static int Mask_calcRunLengthV(int width, unsigned char *frame, int *runLength)
{
    int head;
    int i;
    unsigned char prev;

    if (frame[0] & 1) {
        runLength[0] = -1;
        head = 1;
    } else {
        head = 0;
    }
    runLength[head] = 1;
    prev = frame[0];

    for (i = 1; i < width; i++) {
        if ((frame[i * width] ^ prev) & 1) {
            head++;
            runLength[head] = 1;
            prev = frame[i * width];
        } else {
            runLength[head]++;
        }
    }

    return head + 1;
}

// ADDRESS: FIRMWAREEXE 0x002d5b8c
int Mask_evaluateSymbol(int width, unsigned char *frame)
{
    int x, y;
    int demerit = 0;
    int runLength[QRSPEC_WIDTH_MAX + 1];
    int length;

    demerit += Mask_calcN2(width, frame);

    for (y = 0; y < width; y++) {
        length = Mask_calcRunLengthH(width, frame + y * width, runLength);
        demerit += Mask_calcN1N3(length, runLength);
    }

    for (x = 0; x < width; x++) {
        length = Mask_calcRunLengthV(width, frame + x, runLength);
        demerit += Mask_calcN1N3(length, runLength);
    }

    return demerit;
}
// ADDRESS: FIRMWAREEXE 0x002d5d38
// SYMBOL: Mask_writeFormatInformation
/* Format-information writer (0x002d5d38, 150B). Returns twice the
 * count of set format bits (Mask_mask penalty input). Stock first
 * store walks row 8 descending columns via pre-decrement pointer
 * (strb [ptr,#-1]!); second loop counter runs 0..6. */
unsigned int Mask_writeFormatInformation(unsigned int width, unsigned char *frame, int mask, QRecLevel level)
{
    unsigned int data = QRspec_getFormatInfo(mask, level);
    unsigned int black = 0;
    unsigned char *p = frame + 9 * width;
    int i;

    for (i = 0; i < 8; i++) {
        unsigned char mod;
        if (data & 1U) {
            mod = 133;
            black += 2;
        } else {
            mod = 132;
        }
        *--p = mod;
        if (i < 6)
            frame[8 + i * width] = mod;
        else
            frame[8 + (i + 1) * width] = mod;
        data >>= 1;
    }
    for (i = 0; i < 7; i++) {
        unsigned char mod;
        if (data & 1U) {
            mod = 133;
            black += 2;
        } else {
            mod = 132;
        }
        frame[8 + (width - 7 + i) * width] = mod;
        if (i == 0)
            frame[7 + 8 * width] = mod;
        else
            frame[(6 - i) + 8 * width] = mod;
        data >>= 1;
    }
    return black;
}

/* Stock mask.c:145: static const MaskMaker maskMakers[8] @0x6188c8 (.rodata
 * sec15, 32B OBJECT LOCAL; DWARF const array of MaskMaker typedef
 * unsigned int(unsigned int, const unsigned char*, unsigned char*)). Constant
 * table emitted in .rodata, not .data.rel.ro; order verified against
 * .rodata words Mask_mask0..7 (thumb +1). A second LOCAL 16B OBJECT
 * also named maskMakers @0x618a7c (sec15) holds the MQR file's own
 * Mask_mask0..3 (0x2d60dc/0x2d6120/0x2d618c/0x2d61ec, thumb +1 words);
 * this TU's 8-entry table binds 0x6188c8 only. */
typedef unsigned int (*MaskMaker)(unsigned int, const unsigned char *, unsigned char *);
static const MaskMaker maskMakers[8] = {
    Mask_mask0, Mask_mask1, Mask_mask2, Mask_mask3,
    Mask_mask4, Mask_mask5, Mask_mask6, Mask_mask7
};

// ADDRESS: FIRMWAREEXE 0x002d5dd0
// SYMBOL: Mask_makeMask
unsigned char *Mask_makeMask(unsigned int width, unsigned char *frame, int mask, QRecLevel level)
{
    unsigned char *buf;

    if ((unsigned int)mask > 7) {
        errno = EINVAL;
        return NULL;
    }
    buf = (unsigned char *)malloc(width * width);
    if (buf != NULL) {
        maskMakers[mask](width, frame, buf);
        Mask_writeFormatInformation(width, buf, mask, level);
    }
    return buf;
}

#define N4 (10)

/* Stock mask.c Mask_mask (0x002d5e24, 206B): upstream third_party/
 * libqrencode/mask.c verbatim (DWARF: width unsigned int, level
 * QRecLevel; same r2 passthrough to Mask_writeFormatInformation). */
// ADDRESS: FIRMWAREEXE 0x002d5e24
// SYMBOL: Mask_mask
unsigned char *Mask_mask(unsigned int width, unsigned char *frame, QRecLevel level)
{
    int i;
    unsigned char *mask, *bestMask;
    int minDemerit = INT_MAX;
    unsigned int blacks;
    int bratio;
    int demerit;
    unsigned int w2 = width * width;

    mask = (unsigned char *)malloc(w2);
    if (mask == NULL)
        return NULL;
    bestMask = (unsigned char *)malloc(w2);
    if (bestMask == NULL) {
        free(mask);
        return NULL;
    }

    for (i = 0; i < 8; i++) {
        demerit = 0;
        blacks = maskMakers[i](width, frame, mask);
        blacks += Mask_writeFormatInformation(width, mask, i, level);
        bratio = (200 * blacks + w2) / w2 / 2;
        demerit = (abs(bratio - 50) / 5) * N4;
        demerit += Mask_evaluateSymbol(width, mask);
        if (demerit < minDemerit) {
            minDemerit = demerit;
            memcpy(bestMask, mask, w2);
        }
    }
    free(mask);
    return bestMask; /* sourceless-LIBRARY aliases below */
}

/* Binary symbol-name aliases for the 3 sourceless LIBRARY rows above
 * (rebrew binder native symbols `_Mask_*`; stock toml name/symbol stay
 * plain `Mask_*`, see SYMBOL lines). Same alias pattern as MMask
 * Mask_mask0..3 in lib_batch7_qrencode.c; aliases emit no code, so
 * bound rows' bytes are unchanged. */
void _Mask_writeFormatInformation(unsigned int width, unsigned char *frame, int mask, QRecLevel level) __attribute__((alias("Mask_writeFormatInformation")));
void _Mask_makeMask(unsigned int width, unsigned char *frame, int mask, QRecLevel level) __attribute__((alias("Mask_makeMask")));
void _Mask_mask(unsigned int width, unsigned char *frame, QRecLevel level) __attribute__((alias("Mask_mask")));
