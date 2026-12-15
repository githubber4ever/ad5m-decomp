// Consolidated TU: zlib 1.2.11 inflate.c (stock STT_FILE inflate.c,
// locals from 0x002a356c with TU-local .rodata tables
// lenfix.6223 @0x61486c 2048B, distfix.6224 @0x61506c 128B,
// order.6252 @0x6150ec 38B — .symtab sec15 .rodata LOCAL OBJECT).
// Only the 8 state-check glue functions are source-backed here (VA
// order 0x002a356c..0x002a57ac, -O3 per rebrew-functions.toml); the
// main inflate() body and table builders in the same STT_FILE range
// stay sourceless/match-lib entries. Do not merge with crc32.c,
// adler32.c, zutil.c (separate STT_FILEs) or -O0/-O2 minizip TUs.
// Attribution: all 8 bound rows are LIBRARY zlib 1.2.11 (inflate.c)
// in rebrew-functions.toml (EXACT, 596B), never first-party
// FUNCTION; sibling inflate bodies (inflateReset 0x2a35e0,
// inflateReset2 0x2a365c, inflateInit2_ 0x2a3750, inflateInit_
// 0x2a3858, inflate 0x2a39a0, inflateEnd 0x2a51b4, inflateGetDictionary
// 0x2a51f8, inflateSetDictionary 0x2a5264, inflateSync 0x2a53c8,
// inflateCopy 0x2a55a0) are sourceless LIBRARY (zlib 1.2.11) —
// never rebind here or retag as FUNCTION.
// Consolidation re-verified 2026-12-15: already class-owned stock
// TU (inflate.c, -O3, 8 LIBRARY EXACT rows); sibling zlib TUs
// (crc32/adler32/zutil/minizip) are distinct STT_FILEs at other
// flags -- merging them here would mix -O3 with -O0/-O2. No move.
// LIBRARY re-probe 2026-12-15 (rebrew 6.154.0, --dry-run --json):
// third_party/zlib -O3 matched=29 (13 EXACT + 16 RELOC, 15392B),
// all already LIBRARY, 0 new; minizip zip.c 44/-O0, unzip.c 34/-O0,
// ioapi.c 16/-O0 likewise all already LIBRARY. The 8 rows here
// stay LIBRARY zlib 1.2.11 (inflate.c), never FUNCTION.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

#define Z_OK 0
#define Z_STREAM_ERROR (-2)

typedef struct gz_header_s {
    int text;
    uLong time;
    int xflags;
    int os;
    Bytef *extra;
    uInt extra_len;
    uInt extra_max;
    Bytef *name;
    uInt name_max;
    Bytef *comment;
    uInt comm_max;
    int hcrc;
    int done;
} gz_header;
typedef gz_header *gz_headerp;

typedef struct code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
} code;

typedef enum {
    HEAD = 16180,
    FLAGS,
    TIME,
    OS,
    EXLEN,
    EXTRA,
    NAME,
    COMMENT,
    HCRC,
    DICTID,
    DICT,
    TYPE,
    TYPEDO,
    STORED,
    COPY_,
    COPY,
    TABLE,
    LENLENS,
    CODELENS,
    LEN_,
    LEN,
    LENEXT,
    DIST,
    DISTEXT,
    MATCH,
    LIT,
    CHECK,
    LENGTH,
    DONE,
    BAD,
    MEM,
    SYNC
} inflate_mode;

#define ENOUGH 1444

// inflate_state: field-for-field the upstream zlib 1.2.11
// inflate.h:82 struct (third_party/zlib/inflate.h, in scope as
// layout ground truth). FAR is empty off-Windows, so the local
// spellings below are offset-identical; do not reorder — every
// glue function above/below addresses state by these offsets
// (e.g. sane/back/was tail, codes[] base for next-codes).
struct inflate_state {
    struct z_stream_s *strm; /* pointer back to this zlib stream */
    inflate_mode mode;          /* current inflate mode */
    int last;                   /* true if processing last block */
    int wrap;                   /* bit 0 zlib, bit 1 gzip, bit 2 validate check */
    int havedict;               /* true if dictionary provided */
    int flags;                  /* gzip header method and flags (0 if zlib) */
    unsigned dmax;              /* zlib header max distance */
    unsigned long check;        /* protected copy of check value */
    unsigned long total;        /* protected copy of output count */
    gz_headerp head;            /* where to save gzip header information */
    unsigned wbits;             /* log base 2 of requested window size */
    unsigned wsize;             /* window size or zero if not using window */
    unsigned whave;             /* valid bytes in the window */
    unsigned wnext;             /* window write index */
    unsigned char *window;      /* allocated sliding window, if needed */
    unsigned long hold;         /* input bit accumulator */
    unsigned bits;              /* number of bits in "in" */
    unsigned length;            /* literal or length of data to copy */
    unsigned offset;            /* distance back to copy string from */
    unsigned extra;             /* extra bits needed */
    code const *lencode;        /* starting table for length/literal codes */
    code const *distcode;       /* starting table for distance codes */
    unsigned lenbits;           /* index bits for length/literal codes */
    unsigned distbits;          /* index bits for distance codes */
    unsigned ncode;             /* number of code length code lengths */
    unsigned nlen;              /* number of length code lengths */
    unsigned ndist;             /* number of distance code lengths */
    unsigned have;              /* number of code lengths in lens[] */
    code *next;                 /* next available space in codes[] */
    unsigned short lens[320];   /* temporary storage for code lengths */
    unsigned short work[288];   /* work area for code table building */
    code codes[ENOUGH];         /* space for code tables */
    int sane;                   /* if false, allow invalid distance too far */
    int back;                   /* bits back of last unprocessed length/lit */
    unsigned was;               /* initial length of match */
};

typedef struct z_stream_s {
    const Bytef *next_in;
    uInt avail_in;
    uLong total_in;
    Bytef *next_out;
    uInt avail_out;
    uLong total_out;
    const char *msg;
    struct inflate_state *state;
    alloc_func zalloc;
    free_func zfree;
    voidpf opaque;
    int data_type;
    uLong adler;
    uLong reserved;
} z_stream;
typedef z_stream *z_streamp;

static int inflateStateCheck(z_streamp strm)
{
    struct inflate_state *state;
    if (strm == NULL ||
        strm->zalloc == (alloc_func)0 || strm->zfree == (free_func)0)
        return 1;
    state = strm->state;
    if (state == NULL || state->strm != strm ||
        state->mode < HEAD || state->mode > SYNC)
        return 1;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002a356c
int inflateResetKeep(z_streamp strm)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm)) return Z_STREAM_ERROR;
    state = strm->state;
    strm->total_in = strm->total_out = state->total = 0;
    strm->msg = NULL;
    if (state->wrap)
        strm->adler = state->wrap & 1;
    state->mode = HEAD;
    state->last = 0;
    state->havedict = 0;
    state->dmax = 32768U;
    state->head = NULL;
    state->hold = 0;
    state->bits = 0;
    state->lencode = state->distcode = state->next = state->codes;
    state->sane = 1;
    state->back = -1;
    return Z_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a393c
int inflatePrime(z_streamp strm, int bits, int value)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm)) return Z_STREAM_ERROR;
    state = strm->state;
    if (bits < 0) {
        state->hold = 0;
        state->bits = 0;
        return Z_OK;
    }
    if (bits > 16 || state->bits + (uInt)bits > 32) return Z_STREAM_ERROR;
    value &= (1L << bits) - 1;
    state->hold += (unsigned)value << state->bits;
    state->bits += (uInt)bits;
    return Z_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a5390
int inflateGetHeader(z_streamp strm, gz_headerp head)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm)) return Z_STREAM_ERROR;
    state = strm->state;
    if ((state->wrap & 2) == 0) return Z_STREAM_ERROR;

    state->head = head;
    head->done = 0;
    return Z_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a5564
int inflateSyncPoint(z_streamp strm)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm)) return Z_STREAM_ERROR;
    state = strm->state;
    return state->mode == STORED && state->bits == 0;
}

// ADDRESS: FIRMWAREEXE 0x002a56d4
int inflateUndermine(z_streamp strm, int subvert)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm)) return Z_STREAM_ERROR;
    state = strm->state;
    (void)subvert;
    state->sane = 1;
    return -3;
}

// ADDRESS: FIRMWAREEXE 0x002a5708
int inflateValidate(z_streamp strm, int check)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm)) return Z_STREAM_ERROR;
    state = strm->state;
    if (check)
        state->wrap |= 4;
    else
        state->wrap &= ~4;
    return Z_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a5748
long inflateMark(z_streamp strm)
{
    struct inflate_state *state;

    if (inflateStateCheck(strm))
        return -(1L << 16);
    state = strm->state;
    return (long)(((unsigned long)((long)state->back)) << 16) +
        (state->mode == COPY ? state->length :
            (state->mode == MATCH ? state->was - state->length : 0));
}

// ADDRESS: FIRMWAREEXE 0x002a57ac
unsigned long inflateCodesUsed(z_streamp strm)
{
    struct inflate_state *state;
    if (inflateStateCheck(strm)) return (unsigned long)-1;
    state = strm->state;
    return (unsigned long)(state->next - state->codes);
}
