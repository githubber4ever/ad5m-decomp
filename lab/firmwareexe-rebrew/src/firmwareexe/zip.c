#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

/* .rodata global (.symtab: zip_copyright @0x615530, 79B, sec 15;
 * twin of unzip.c unz_copyright @0x6154d4/81B). */
const char zip_copyright[] = " zip 1.01 Copyright 1998-2004 Gilles Vollant - http://www.winimage.com/zLibDll";
_Static_assert(sizeof(zip_copyright) == 79, "zip_copyright 79B .rodata (sec 15)");

typedef uint64_t ZPOS64_T;

/* Upstream minizip datablock (zip.c:122-129): next +0x00, avail
 * +0x04, filled +0x08, unused +0x0c, data +0x10; sizeof 4096
 * (SIZEDATA_INDATABLOCK 4080). Stock allocate stores next/filled
 * 0 and avail 4080 at those offsets; add_data appends at
 * data+filled (+0x10+filled). */
#define SIZEDATA_INDATABLOCK (4096 - (4 * 4))
#define ZIP_OK (0)
#define ZIP_INTERNALERROR (-104)

typedef struct linkedlist_datablock_internal_s {
    struct linkedlist_datablock_internal_s *next_datablock; /* +0x00 */
    unsigned long avail_in_this_block;  /* +0x04 */
    unsigned long filled_in_this_block; /* +0x08 */
    unsigned long unused;               /* +0x0c */
    unsigned char data[SIZEDATA_INDATABLOCK]; /* +0x10 */
} linkedlist_datablock_internal;

typedef struct linkedlist_data_s {
    linkedlist_datablock_internal *first_block;
    linkedlist_datablock_internal *last_block;
} linkedlist_data;

#if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ == 4
_Static_assert(sizeof(linkedlist_datablock_internal) == 4096, "datablock 4096B");
_Static_assert(offsetof(linkedlist_datablock_internal, avail_in_this_block) == 0x04, "avail +0x04");
_Static_assert(offsetof(linkedlist_datablock_internal, filled_in_this_block) == 0x08, "filled +0x08");
_Static_assert(offsetof(linkedlist_datablock_internal, data) == 0x10, "data +0x10");
#endif

/* Canonical ioapi.h (third_party/zlib/contrib/minizip/ioapi.h)
 * callback shapes: open_file_func/open64_file_func take
 * (opaque, filename, mode); tell64/seek64 return ZPOS64_T/long.
 * All are 4B function pointers on ARM32, so offsets/sizes below
 * are unchanged; bodies only call zread/zwrite/zerror (already
 * typed here) and copy the 64-def struct verbatim in unzOpen2_64. */
typedef void *(*zip_open_file_func)(void *opaque, const char *filename, int mode);
typedef void *(*zip_open64_file_func)(void *opaque, const void *filename, int mode);
typedef unsigned long (*zip_read_file_func)(void *opaque, void *stream, void *buf, unsigned long size);
typedef unsigned long (*zip_write_file_func)(void *opaque, void *stream, const void *buf, unsigned long size);
typedef unsigned long long (*zip_tell64_file_func)(void *opaque, void *stream);
typedef long (*zip_seek64_file_func)(void *opaque, void *stream, unsigned long long offset, int origin);
typedef long (*zip_tell_file_func)(void *opaque, void *stream);
typedef long (*zip_seek_file_func)(void *opaque, void *stream, unsigned long offset, int origin);
typedef int (*zip_close_file_func)(void *opaque, void *stream);
typedef int (*zip_error_file_func)(void *opaque, void *stream);

typedef struct {
    zip_open64_file_func zopen64_file;
    zip_read_file_func zread_file;
    zip_write_file_func zwrite_file;
    zip_tell64_file_func ztell64_file;
    zip_seek64_file_func zseek64_file;
    zip_close_file_func zclose_file;
    zip_error_file_func zerror_file;
    void *opaque;
} zip_filefunc64_def;

typedef struct {
    zip_filefunc64_def zfile_func64;
    zip_open_file_func zopen32_file;
    zip_tell_file_func ztell32_file;
    zip_seek_file_func zseek32_file;
} zip_filefunc64_32_def;

typedef struct tm_zip_s {
    unsigned int tm_sec;
    unsigned int tm_min;
    unsigned int tm_hour;
    unsigned int tm_mday;
    unsigned int tm_mon;
    unsigned int tm_year;
} tm_zip;

typedef unsigned int uInt;

typedef void *unzFile;
typedef void *zipFile;
typedef unsigned long uLong;

typedef struct zlib_filefunc_def_s {
    zip_open_file_func zopen_file;
    zip_read_file_func zread_file;
    zip_write_file_func zwrite_file;
    zip_tell_file_func ztell_file;
    zip_seek_file_func zseek_file;
    zip_close_file_func zclose_file;
    zip_error_file_func zerror_file;
    void *opaque;
} zlib_filefunc_def;

typedef struct unz_filefunc64_def_s {
    zip_open64_file_func zopen64_file;
    zip_read_file_func zread_file;
    zip_write_file_func zwrite_file;
    zip_tell64_file_func ztell64_file;
    zip_seek64_file_func zseek64_file;
    zip_close_file_func zclose_file;
    zip_error_file_func zerror_file;
    void *opaque;
} unz_filefunc64_def;

typedef struct unz_filefunc64_32_def_s {
    unz_filefunc64_def zfile_func64;
    zip_open_file_func zopen32_file;
    zip_tell_file_func ztell32_file;
    zip_seek_file_func zseek32_file;
} unz_filefunc64_32_def;

typedef struct unz_global_info64_s {
    ZPOS64_T number_entry;
    uLong size_comment;
} unz_global_info64;

/* pzlib_filefunc64_32_def is the typed unz_filefunc64_32_def*
 * (ioapi.c/unzip.c twin), not void*: unzOpen2/unzOpen2_64 build it
 * on-stack and pass its address. Same void* spelling exists in
 * lib_batch7_zlib_minizip.c (outside this run's scope). */
extern unzFile unzOpenInternal(const void *path, const unz_filefunc64_32_def *pzlib_filefunc64_32_def, int is64bitOpenFunction);
/* Upstream zip.c wrappers forward to zipOpen3/zipCloseFileInZipRaw
 * (bodies staged below; bound in lib_batch7_zlib_minizip.c). */
extern zipFile zipOpen3(const void *pathname, int append, void *globalcomment, void *pzlib_filefunc64_32_def);
extern int zipCloseFileInZipRaw(zipFile file, uLong uncompressed_size, uLong crc32);
extern void fill_zlib_filefunc64_32_def_from_filefunc32(unz_filefunc64_32_def *p_filefunc64_32, const zlib_filefunc_def *p_filefunc32);
/* Upstream unzip.c: unz64local_GetCurrentFileInfoInternal(file, pfile_info,
 * pfile_info_internal, szFileName, fileNameBufferSize, extraField,
 * extraFieldBufferSize, szComment, commentBufferSize). The first two
 * out-params are unz_file_info64{,_internal}*, not size fields (previous
 * decl passed &s->size_filename/&s->size_extrafield, mis-typed). */
/* unz64local_GetCurrentFileInfoInternal (0x2a8164) memcpy's 0x58B to
 * pfile_info and reads size_filename at +0x28, size_extrafield at
 * +0x2c (stack base+0x58/+0x5c); previous layout put them at
 * +0x18/+0x70 and made sizeof 0x74, shifting the embedded
 * cur_file_info_internal in unzSetOffset64 from stock +0xd8 to +0xf4. */
/* Canonical twin layout per unzip.c (same FILE block): cur_file_info
 * at +0x80 (0x58; fields below per unzip.c unz_file_info64 -- head
 * getShort x4 +0x00..0x0c, dos_date +0x10, crc +0x14, compressed/
 * uncompressed strd +0x18/+0x20, sizes +0x28..+0x30, disk/internal/
 * external +0x34..+0x3c, modified_date tm_zip +0x40 (6x uInt, 0x18;
 * tm_unz in unzip.c twin, identical layout)). cur_file_info_internal
 * at +0xd8 is upstream unz_file_info64_internal (single ZPOS64_T
 * offset_curfile, 0x08), then pfile_in_zip_read at +0xe0
 * (unzClose ldr [this,#224]), encrypted +0xe4 (zeroed by
 * unzOpenInternal, set 1 after crypt-header read in
 * unzOpenCurrentFile3, checked in unzReadCurrentFile), isZip64
 * +0xe8 (unzOpenInternal str.w [this,#232] is64bitOpenFunction
 * spill); sizeof 0x100. Previous 0x40 tail made sizeof 0x118.
 * This TU's bodies only pass &cur_file_info (+0x80)
 * and &cur_file_info_internal (+0xd8), unchanged either way.
 * Field names encrypted/isZip64/offset_curfile and the
 * central-dir span below follow pinned upstream unzip.c
 * (third_party/zlib/contrib/minizip/unzip.c unz64_s); the
 * unzip.c twin in this repo still spells +0xe4/+0xe8
 * is_started/isOpen from stock store shapes -- same offsets. */
typedef struct unz_file_info64_s {
    uInt version_made_by;      /* +0x00 */
    uInt version_needed;       /* +0x04 */
    uInt flag_bits;            /* +0x08 */
    uInt compression_method;   /* +0x0c */
    uInt dos_date;             /* +0x10 */
    uLong crc;                 /* +0x14 */
    ZPOS64_T compressed_size;  /* +0x18 */
    ZPOS64_T uncompressed_size;/* +0x20 */
    uLong size_filename;       /* +0x28 */
    uLong size_extrafield;     /* +0x2c */
    uLong size_comment;        /* +0x30 */
    uInt disk_number_start;    /* +0x34 */
    uInt internal_fa;          /* +0x38 */
    uLong external_fa;         /* +0x3c */
    tm_zip modified_date;      /* +0x40 (0x18) */
} unz_file_info64;

/* Offset pins (ARM32: uLong 4B, ZPOS64_T 8-aligned members at
 * +0x18/+0x20 as in unzip.c twin). Guards emit no code; guarded to
 * 32-bit so host 64-bit syntax checks (uLong 8B) still parse. */
#if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ == 4
_Static_assert(sizeof(unz_file_info64) == 0x58, "unz_file_info64 size");
_Static_assert(offsetof(unz_file_info64, size_filename) == 0x28, "size_filename +0x28");
_Static_assert(offsetof(unz_file_info64, size_extrafield) == 0x2c, "size_extrafield +0x2c");
_Static_assert(offsetof(unz_file_info64, size_comment) == 0x30, "size_comment +0x30");
_Static_assert(offsetof(unz_file_info64, modified_date) == 0x40, "modified_date +0x40");
#endif
typedef struct unz_file_info64_internal_s {
    ZPOS64_T offset_curfile; /* +0xd8 in unz64_s (upstream unz_file_info64_internal, 0x08) */
} unz_file_info64_internal;
extern int unz64local_GetCurrentFileInfoInternal(unzFile file, unz_file_info64 *pfile_info, unz_file_info64_internal *pfile_info_internal, char *szFileName, unsigned long fileNameBufferSize, void *extraField, unsigned long extraFieldBufferSize, char *szComment, unsigned long commentBufferSize);
extern long call_zseek64(const zip_filefunc64_32_def *pfilefunc, void *filestream, ZPOS64_T offset, int origin);
extern ZPOS64_T call_ztell64(const zip_filefunc64_32_def *pfilefunc, void *filestream);
#define ZIP_BUFREADCOMMENT (0x400)
#define ZIP_ZSEEK_END (2)
#define ZIP_ZSEEK_SET (0)
static linkedlist_datablock_internal *allocate_new_datablock(void);
static void free_datablock(linkedlist_datablock_internal *ldi);

typedef struct file_in_zip64_read_info_s file_in_zip64_read_info_s;
/* Canonical twin layout per unzip.c (same FILE block, stock alloc
 * malloc(0x100) in unzOpenInternal @0x2a7eb6): unz_filefunc64_32_def
 * +0x00 (0x2c: 0x20 filefunc64 + zopen32/ztell32/zseek32), is64bit
 * +0x2c (str [s+44] @0x2a79fe), filestream +0x30 (str [s+48]
 * @0x2a7a16), gi +0x38 (16B copy in unzGetGlobalInfo64 @0x2a803a),
 * byte_before_the_zipfile +0x48, num_file +0x50, pos +0x58,
 * current_file_ok +0x60, central_pos +0x68, size_central_dir
 * +0x70, offset_central_dir +0x78 (upstream unz64_s,
 * strd stores in unzOpenInternal 0x002a7db0/0x002a7de4/0x002a7e9e),
 * cur_file_info +0x80, internal +0xd8,
 * pfile_in_zip_read +0xe0, encrypted +0xe4, isZip64 +0xe8,
 * keys +0xec, pcrc_32_tab +0xf8; sizeof 0x100. Previous head
 * reserved 0x38 + gi + 0x08 pad collapsed is64bit/filestream/
 * byte_before_the_zipfile into opaque reserved spans. */
typedef struct unz64_s {
    unz_filefunc64_32_def zfile_func64; /* +0x00 (0x2c) */
    int is64bitOpenFunction;            /* +0x2c */
    void *filestream;                   /* +0x30 */
    /* +0x34: 8B-alignment pad before gi's ZPOS64_T number_entry
     * (upstream unzip.c unz64_s has no member here; the word exists
     * only to align gi to +0x38 on ARM32). Never a named field. */
    uint8_t alignment_pad_before_gi[4]; /* +0x34 */
    unz_global_info64 gi;               /* +0x38 (0x10: number_entry + size_comment) */
    ZPOS64_T byte_before_the_zipfile;   /* +0x48 */
    ZPOS64_T num_file;                  /* +0x50 */
    ZPOS64_T pos_in_central_dir;        /* +0x58 */
    ZPOS64_T current_file_ok;           /* +0x60 */
    ZPOS64_T central_pos;               /* +0x68 (upstream unz64_s) */
    ZPOS64_T size_central_dir;          /* +0x70 (upstream unz64_s) */
    ZPOS64_T offset_central_dir;        /* +0x78 (upstream unz64_s) */
    unz_file_info64 cur_file_info;      /* +0x80 (0x58) */
    unz_file_info64_internal cur_file_info_internal; /* +0xd8 (0x08) */
    file_in_zip64_read_info_s *pfile_in_zip_read;    /* +0xe0 */
    int encrypted;                      /* +0xe4 */
    int isZip64;                        /* +0xe8 */
    unsigned long keys[3];              /* +0xec */
    const unsigned long *pcrc_32_tab;   /* +0xf8 */
} unz64_s;

#if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ == 4
_Static_assert(offsetof(unz64_s, zfile_func64) == 0x00, "zfile_func64 +0x00");
_Static_assert(offsetof(unz64_s, is64bitOpenFunction) == 0x2c, "is64bitOpenFunction +0x2c");
_Static_assert(offsetof(unz64_s, filestream) == 0x30, "filestream +0x30");
_Static_assert(offsetof(unz64_s, alignment_pad_before_gi) == 0x34, "alignment pad +0x34");
_Static_assert(offsetof(unz64_s, gi) == 0x38, "gi +0x38");
_Static_assert(offsetof(unz64_s, byte_before_the_zipfile) == 0x48, "byte_before_the_zipfile +0x48");
_Static_assert(offsetof(unz64_s, num_file) == 0x50, "num_file +0x50");
_Static_assert(offsetof(unz64_s, pos_in_central_dir) == 0x58, "pos_in_central_dir +0x58");
_Static_assert(offsetof(unz64_s, cur_file_info) == 0x80, "cur_file_info +0x80");
_Static_assert(offsetof(unz64_s, cur_file_info_internal) == 0xd8, "cur_file_info_internal +0xd8");
_Static_assert(offsetof(unz64_s, pfile_in_zip_read) == 0xe0, "pfile_in_zip_read +0xe0");
_Static_assert(offsetof(unz64_s, encrypted) == 0xe4, "encrypted +0xe4");
_Static_assert(offsetof(unz64_s, isZip64) == 0xe8, "isZip64 +0xe8");
_Static_assert(offsetof(unz64_s, keys) == 0xec, "keys +0xec");
_Static_assert(offsetof(unz64_s, pcrc_32_tab) == 0xf8, "pcrc_32_tab +0xf8");
_Static_assert(sizeof(unz64_s) == 0x100, "unz64_s size (malloc 0x100 in unzOpenInternal)");
#endif

/* TU layout: minizip zip.c+unzip.c fragments, -O0 (toml rows). Bodies in binary
 * VA order. Verified in .symtab (objdump -t, FILE blocks):
 *   unzip.c FILE 0x002a6f9c..0x002a8d90 (locals decrypt_byte..
 *   unz64local_CheckCurrentFileCoherencyHeader) -- global unzOpen2*
 *   @0x002a7ef8/@0x002a7f3c sit contiguously inside this span, between
 *   unzOpenInternal @0x002a798c and unz64local_DosDateToTmuDate
 *   @0x002a8088; unzSetOffset64 @0x002a9c38 is the last global of the
 *   same span (after unzGetOffset @0x002a9c10).
 *   zip.c FILE 0x002a9ce0..0x002aa7a0 (locals decrypt_byte, update_keys
 *   @0x002a9d14, init_keys @0x002a9da8, crypthead, linkedlist helpers,
 *   zip64local_* @0x002aa128..0x002aa3f0, SearchCentralDir*).
 * So the three unzip.c globals first, then the zip.c locals: VA order
 * and FILE order agree. They stay here because unzip.c is outside this
 * run's allowed paths (no cross-file rebind possible), grouped at
 * their true VA position instead of trailing the zip.c bodies.
 * Attribution: all 20 bodies are LIBRARY (zlib 1.2.11 contrib/minizip,
 * third_party/zlib/contrib/minizip/{unzip.c,zip.c}), never FUNCTION/GAME.
 * LIBRARY audit re-confirmed 2026-12-15 (rebrew 6.154.0): all
 * 20 toml rows bound here are kind=LIBRARY (12 EXACT/8 RELOC,
 * 3702B, -O0); note tiers are "minizip (zip.c)" x5,
 * "minizip (zlib 1.2.11)" x11, "minizip (unzip.c)" x3, and
 * init_keys @0x002a9da8/90B EXACT has note=None
 * (symbol=_init_keys) -- normalize its note to
 * "minizip (zip.c)" via toml owner (`rebrew metadata`/match-lib
 * --apply), never by hand-editing rebrew-functions.toml here.
 * Upstream source-tree match-lib could not be re-probed this run:
 * third_party/zlib submodule is uninitialized in this worktree
 * (`git submodule status` leading `-`); toolchain-archive probes
 * re-run 2026-12-15 (match-lib --dry-run: libstdc++.a 5 matched
 * 170B already LIBRARY, libc_nonshared.a 5 matched 96B still
 * untomled, libgcc.a/libsupc++.a 0) touch none of this TU's VAs
 * -- see ff_batch8_final_o2.cpp header.
 * Binding tiers in rebrew-functions.toml (verified 2026-12-14):
 * all 20 rows are now file=+kind=LIBRARY+symbol=_<name> bound to
 * this TU (`rebrew library bind-source <VA> src/firmwareexe/zip.c
 * --symbol _<name>` applied for the crypthead/datablock/linkedlist/
 * getByte..getLong64/SearchCentralDir rows, unzOpen2{,_64}/unzSetOffset64,
 * and init_keys; the 5 pre-bound rows keep their existing binds).
 * `rebrew test src/firmwareexe/zip.c --no-promote` passes 20/20.
 * `rebrew source register` must not be used here: it tags them
 * kind=FUNCTION (GAME) with bogus symbols.
 * Consolidation staging: zipOpen @0x002ab390 / zipOpen64
 * @0x002ab3b0 / zipCloseFileInZip @0x002ac8c4 (STT_FILE zip.c,
 * -O0, cpp_elf_import consolidate plan: movable, conflict-free)
 * staged unanchored at foot of TU. Bodies verbatim from
 * lib_batch7_zlib_minizip.c (same -O0 flags; that file is outside
 * this run's writable scope, so anchored bindings stay there --
 * do not anchor: duplicate VA). Live rehome probe: `source rehome
 * 0x002ab390=src/firmwareexe/zip.c` refuses ("does not define
 * zipOpen") pre-move; `binding rebind` refuses .cpp/.c? roots --
 * a toml-scoped lane must rehome atomically with source-anchor
 * removal. `rebrew-library bind-source` needs _<name> symbols and
 * ACTIVE-row rebind first (see header). */
// ADDRESS: FIRMWAREEXE 0x002a7ef8
// SYMBOL: unzOpen2
unzFile unzOpen2(const char *path, zlib_filefunc_def *filefunc32)
{
    unz_filefunc64_32_def filefunc64_32;

    if (filefunc32 != NULL) {
        fill_zlib_filefunc64_32_def_from_filefunc32(&filefunc64_32, filefunc32);
        return unzOpenInternal(path, &filefunc64_32, 0);
    }
    else {
        return unzOpenInternal(path, NULL, 0);
    }
}

// ADDRESS: FIRMWAREEXE 0x002a7f3c
// SYMBOL: unzOpen2_64
unzFile unzOpen2_64(const char *path, unz_filefunc64_def *filefunc64)
{
    unz_filefunc64_32_def filefunc64_32;

    if (filefunc64 != NULL) {
        filefunc64_32.zfile_func64 = *filefunc64;
        filefunc64_32.ztell32_file = NULL;
        filefunc64_32.zseek32_file = NULL;
        return unzOpenInternal(path, &filefunc64_32, 1);
    }
    else {
        return unzOpenInternal(path, NULL, 1);
    }
}

// ADDRESS: FIRMWAREEXE 0x002a9c38
// SYMBOL: unzSetOffset64
int unzSetOffset64(unzFile file, ZPOS64_T offset)
{
    unz64_s *s;
    int err;

    if (file == NULL)
        return -102;
    s = (unz64_s *)file;
    s->pos_in_central_dir = offset;
    s->num_file = s->gi.number_entry;
    err = unz64local_GetCurrentFileInfoInternal(file, &s->cur_file_info, &s->cur_file_info_internal, NULL, 0, NULL, 0, NULL, 0);
    s->current_file_ok = (err == 0);
    return err;
}

// zip.c twin helper; bound row lives in unzip.c
static int decrypt_byte(unsigned long *pkeys, const unsigned long *pcrc_32_tab)
{
    unsigned temp;
    temp = ((unsigned)(*(pkeys + 2)) & 0xffff) | 2;
    return (int)(((temp * (temp ^ 1)) >> 8) & 0xff);
}

// ADDRESS: FIRMWAREEXE 0x002a9d14
// SYMBOL: update_keys
static int update_keys(unsigned long *pkeys, const unsigned long *pcrc_32_tab, int c)
{
    (*(pkeys + 0)) = (*(pcrc_32_tab + (((int)(*(pkeys + 0)) ^ c) & 0xff))) ^ ((*(pkeys + 0)) >> 8);
    (*(pkeys + 1)) += (*(pkeys + 0)) & 0xff;
    (*(pkeys + 1)) = (*(pkeys + 1)) * 134775813L + 1;
    {
        register int keyshift = (int)((*(pkeys + 1)) >> 24);
        (*(pkeys + 2)) = (*(pcrc_32_tab + (((int)(*(pkeys + 2)) ^ keyshift) & 0xff))) ^ ((*(pkeys + 2)) >> 8);
    }
    return c;
}

// ADDRESS: FIRMWAREEXE 0x002a9da8
// SYMBOL: init_keys
static void init_keys(const char *password, unsigned long *keys, const unsigned long *pcrc_32_tab)
{
    keys[0] = 0x12345678UL;
    keys[1] = 0x23456789UL;
    keys[2] = 0x34567890UL;
    while (*password) {
        update_keys(keys, pcrc_32_tab, (unsigned char)*password);
        password++;
    }
}

#define ZIP_ZENCODE(pkeys, pcrc_32_tab, c, tt) (tt = decrypt_byte(pkeys, pcrc_32_tab), update_keys(pkeys, pcrc_32_tab, c), tt ^ (c))
// ADDRESS: FIRMWAREEXE 0x002a9e04
// SYMBOL: crypthead
static int crypthead(const char *passwd, unsigned char *buf, int bufSize, unsigned long *pkeys, const unsigned long *pcrc_32_tab, unsigned long crcForCrypting)
{
    int n;
    int t;
    int c;
    unsigned char header[12 - 2];
    /* .symtab: calls.6635 @0x6a2c94, 4B OBJECT LOCAL .bss (sec 26) =
     * file-static counter; spelled static here (LOCAL since the
     * suffix is compiler-assigned, not a source-level GLOBAL). */
    static unsigned calls = 0;
    if (bufSize < 12)
        return 0;
    if (++calls == 1) {
        srand((unsigned)(time(NULL) ^ 3141592654UL));
    }
    init_keys(passwd, pkeys, pcrc_32_tab);
    for (n = 0; n < 12 - 2; n++) {
        c = (rand() >> 7) & 0xff;
        header[n] = (unsigned char)ZIP_ZENCODE(pkeys, pcrc_32_tab, c, t);
    }
    init_keys(passwd, pkeys, pcrc_32_tab);
    for (n = 0; n < 12 - 2; n++) {
        buf[n] = (unsigned char)ZIP_ZENCODE(pkeys, pcrc_32_tab, header[n], t);
    }
    buf[n++] = (unsigned char)ZIP_ZENCODE(pkeys, pcrc_32_tab, (int)(crcForCrypting >> 16) & 0xff, t);
    buf[n++] = (unsigned char)ZIP_ZENCODE(pkeys, pcrc_32_tab, (int)(crcForCrypting >> 24) & 0xff, t);
    return n;
}
#undef ZIP_ZENCODE

// ADDRESS: FIRMWAREEXE 0x002a9f84
// SYMBOL: allocate_new_datablock
static linkedlist_datablock_internal *allocate_new_datablock(void)
{
    linkedlist_datablock_internal *ldi;
    ldi = (linkedlist_datablock_internal *)malloc(sizeof(linkedlist_datablock_internal));
    if (ldi != NULL) {
        ldi->next_datablock = NULL;
        ldi->filled_in_this_block = 0;
        ldi->avail_in_this_block = SIZEDATA_INDATABLOCK;
    }
    return ldi;
}

// ADDRESS: FIRMWAREEXE 0x002a9fbc
// SYMBOL: free_datablock
static void free_datablock(linkedlist_datablock_internal *ldi)
{
    linkedlist_datablock_internal *ldi_next;
    while (ldi != NULL) {
        ldi_next = ldi->next_datablock;
        if (ldi != NULL)
            free(ldi);
        ldi = ldi_next;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a9fe8
// SYMBOL: init_linkedlist
static void init_linkedlist(linkedlist_data *ll)
{
    ll->first_block = ll->last_block = NULL;
}

// ADDRESS: FIRMWAREEXE 0x002aa008
// SYMBOL: free_linkedlist
static void free_linkedlist(linkedlist_data *ll)
{
    free_datablock(ll->first_block);
    ll->first_block = ll->last_block = NULL;
}

// ADDRESS: FIRMWAREEXE 0x002aa030
// SYMBOL: add_data_in_datablock
static int add_data_in_datablock(linkedlist_data *ll, const void *buf, unsigned long len)
{
    linkedlist_datablock_internal *ldi;
    unsigned char *buf_c;
    unsigned long copied;
    unsigned long i;
    unsigned char *dest;
    if (ll == NULL)
        return ZIP_INTERNALERROR;
    if (ll->last_block == NULL) {
        ll->first_block = ll->last_block = allocate_new_datablock();
        if (ll->first_block == NULL)
            return ZIP_INTERNALERROR;
    }
    ldi = ll->last_block;
    buf_c = (unsigned char *)buf;
    while (len > 0) {
        if (ldi->avail_in_this_block == 0) {
            ldi->next_datablock = allocate_new_datablock();
            if (ldi->next_datablock == NULL)
                return ZIP_INTERNALERROR;
            ldi = ldi->next_datablock;
            ll->last_block = ldi;
        }
        if (ldi->avail_in_this_block < len)
            copied = ldi->avail_in_this_block;
        else
            copied = len;
        dest = &ldi->data[ldi->filled_in_this_block];
        for (i = 0; i < copied; i++)
            dest[i] = buf_c[i];
        ldi->filled_in_this_block += copied;
        ldi->avail_in_this_block -= copied;
        buf_c += copied;
        len -= copied;
    }
    return ZIP_OK;
}

// ADDRESS: FIRMWAREEXE 0x002aa128
// SYMBOL: zip64local_putValue
static int zip64local_putValue(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, ZPOS64_T x, int nbByte)
{
    unsigned char buf[8];
    int n;
    for (n = 0; n < nbByte; n++) {
        buf[n] = (unsigned char)(x & 0xff);
        x >>= 8;
    }
    if (x != 0) {
        for (n = 0; n < nbByte; n++) {
            buf[n] = 0xff;
        }
    }
    if ((*(pzlib_filefunc_def->zfile_func64.zwrite_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, buf, (unsigned long)nbByte) != (unsigned long)nbByte)
        return -1;
    else
        return 0;
}

// ADDRESS: FIRMWAREEXE 0x002aa1bc
// SYMBOL: zip64local_putValue_inmemory
static void zip64local_putValue_inmemory(void *dest, ZPOS64_T x, int nbByte)
{
    unsigned char *buf = (unsigned char *)dest;
    int n;
    for (n = 0; n < nbByte; n++) {
        buf[n] = (unsigned char)(x & 0xff);
        x >>= 8;
    }

    if (x != 0) {
        for (n = 0; n < nbByte; n++) {
            buf[n] = 0xff;
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x002aa228
// SYMBOL: zip64local_TmzDateToDosDate
static unsigned long zip64local_TmzDateToDosDate(const tm_zip *ptm)
{
    unsigned long year = (unsigned long)ptm->tm_year;
    if (year >= 1980)
        year -= 1980;
    else if (year >= 80)
        year -= 80;
    return (unsigned long)(((ptm->tm_mday) + (32 * (ptm->tm_mon + 1)) + (512 * year)) << 16) |
           ((ptm->tm_sec / 2) + (32 * ptm->tm_min) + (2048 * (unsigned long)ptm->tm_hour));
}

// ADDRESS: FIRMWAREEXE 0x002aa290
// SYMBOL: zip64local_getByte
static int zip64local_getByte(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, int *pi)
{
    unsigned char c;
    int err = (int)(*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, &c, 1);
    if (err == 1) {
        *pi = (int)c;
        return 0;
    }
    else {
        if ((*(pzlib_filefunc_def->zfile_func64.zerror_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream))
            return -1;
        else
            return 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x002aa2e8
// SYMBOL: zip64local_getShort
static int zip64local_getShort(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, unsigned long *pX)
{
    unsigned long x;
    int i = 0;
    int err;
    err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = (unsigned long)i;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((unsigned long)i) << 8;
    if (err == 0)
        *pX = x;
    else
        *pX = 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002aa34c
// SYMBOL: zip64local_getLong
static int zip64local_getLong(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, unsigned long *pX)
{
    unsigned long x;
    int i = 0;
    int err;
    err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = (unsigned long)i;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((unsigned long)i) << 8;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((unsigned long)i) << 16;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((unsigned long)i) << 24;
    if (err == 0)
        *pX = x;
    else
        *pX = 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002aa3f0
// SYMBOL: zip64local_getLong64
static int zip64local_getLong64(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, ZPOS64_T *pX)
{
    ZPOS64_T x;
    int i = 0;
    int err;
    err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x = (ZPOS64_T)i;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 8;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 16;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 24;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 32;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 40;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 48;
    if (err == 0)
        err = zip64local_getByte(pzlib_filefunc_def, filestream, &i);
    x += ((ZPOS64_T)i) << 56;
    if (err == 0)
        *pX = x;
    else
        *pX = 0;
    return err;
}

// ADDRESS: FIRMWAREEXE 0x002aa5d4
// SYMBOL: zip64local_SearchCentralDir
static ZPOS64_T zip64local_SearchCentralDir(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream)
{
    unsigned char *buf;
    ZPOS64_T uSizeFile;
    ZPOS64_T uBackRead;
    ZPOS64_T uMaxBack = 0xffff;
    ZPOS64_T uPosFound = 0;
    if (call_zseek64(pzlib_filefunc_def, filestream, 0, ZIP_ZSEEK_END) != 0)
        return 0;
    uSizeFile = call_ztell64(pzlib_filefunc_def, filestream);
    if (uMaxBack > uSizeFile)
        uMaxBack = uSizeFile;
    buf = (unsigned char *)malloc((ZIP_BUFREADCOMMENT + 4) * sizeof(unsigned char));
    if (buf == NULL)
        return 0;
    uBackRead = 4;
    while (uBackRead < uMaxBack) {
        unsigned long uReadSize;
        ZPOS64_T uReadPos;
        int i;
        if (uBackRead + ZIP_BUFREADCOMMENT > uMaxBack)
            uBackRead = uMaxBack;
        else
            uBackRead += ZIP_BUFREADCOMMENT;
        uReadPos = uSizeFile - uBackRead;
        uReadSize = ((ZIP_BUFREADCOMMENT + 4) < (uSizeFile - uReadPos)) ? (ZIP_BUFREADCOMMENT + 4) : (unsigned long)(uSizeFile - uReadPos);
        if (call_zseek64(pzlib_filefunc_def, filestream, uReadPos, ZIP_ZSEEK_SET) != 0)
            break;
        if ((*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, buf, uReadSize) != uReadSize)
            break;
        for (i = (int)uReadSize - 3; (i--) > 0;) {
            if ((buf[i] == 0x50) && (buf[i + 1] == 0x4b) && (buf[i + 2] == 0x05) && (buf[i + 3] == 0x06)) {
                uPosFound = uReadPos + i;
                break;
            }
        }
        if (uPosFound != 0)
            break;
    }
    if (buf) free(buf);
    return uPosFound;
}

// ADDRESS: FIRMWAREEXE 0x002aa7a0
// SYMBOL: zip64local_SearchCentralDir64
static ZPOS64_T zip64local_SearchCentralDir64(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream)
{
    unsigned char *buf;
    ZPOS64_T uSizeFile;
    ZPOS64_T uBackRead;
    ZPOS64_T uMaxBack = 0xffff;
    ZPOS64_T uPosFound = 0;
    unsigned long uL;
    ZPOS64_T relativeOffset;
    if (call_zseek64(pzlib_filefunc_def, filestream, 0, ZIP_ZSEEK_END) != 0)
        return 0;
    uSizeFile = call_ztell64(pzlib_filefunc_def, filestream);
    if (uMaxBack > uSizeFile)
        uMaxBack = uSizeFile;
    buf = (unsigned char *)malloc((ZIP_BUFREADCOMMENT + 4) * sizeof(unsigned char));
    if (buf == NULL)
        return 0;
    uBackRead = 4;
    while (uBackRead < uMaxBack) {
        unsigned long uReadSize;
        ZPOS64_T uReadPos;
        int i;
        if (uBackRead + ZIP_BUFREADCOMMENT > uMaxBack)
            uBackRead = uMaxBack;
        else
            uBackRead += ZIP_BUFREADCOMMENT;
        uReadPos = uSizeFile - uBackRead;
        uReadSize = ((ZIP_BUFREADCOMMENT + 4) < (uSizeFile - uReadPos)) ? (ZIP_BUFREADCOMMENT + 4) : (unsigned long)(uSizeFile - uReadPos);
        if (call_zseek64(pzlib_filefunc_def, filestream, uReadPos, ZIP_ZSEEK_SET) != 0)
            break;
        if ((*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, buf, uReadSize) != uReadSize)
            break;
        for (i = (int)uReadSize - 3; (i--) > 0;) {
            if ((buf[i] == 0x50) && (buf[i + 1] == 0x4b) && (buf[i + 2] == 0x06) && (buf[i + 3] == 0x07)) {
                uPosFound = uReadPos + i;
                break;
            }
        }
        if (uPosFound != 0)
            break;
    }
    if (buf) free(buf);
    if (uPosFound == 0)
        return 0;
    if (call_zseek64(pzlib_filefunc_def, filestream, uPosFound, ZIP_ZSEEK_SET) != 0)
        return 0;
    if (zip64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (zip64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (uL != 0)
        return 0;
    if (zip64local_getLong64(pzlib_filefunc_def, filestream, &relativeOffset) != 0)
        return 0;
    if (zip64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (uL != 1)
        return 0;
    if (call_zseek64(pzlib_filefunc_def, filestream, relativeOffset, ZIP_ZSEEK_SET) != 0)
        return 0;
    if (zip64local_getLong(pzlib_filefunc_def, filestream, &uL) != 0)
        return 0;
    if (uL != 0x06064b50UL)
        return 0;
    return relativeOffset;
}

zipFile zipOpen(const char *pathname, int append) { return zipOpen3((const void *)pathname, append, NULL, NULL); }
zipFile zipOpen64(const void *pathname, int append) { return zipOpen3(pathname, append, NULL, NULL); }
int zipCloseFileInZip(zipFile file) { return zipCloseFileInZipRaw(file, 0, 0); }
