#include <stddef.h>
#include <stdint.h>

/* TU layout: minizip unzip.c (unzip.c FILE block 0x002a6f9c..0x002a9ce0
   locals + globals through decrypt_byte 0x002a9ce0), -O0. Verified in
   firmwareExe .symtab (nm -S): FILE locals decrypt_byte 0x002a6f9c /
   update_keys 0x002a6fd0 / init_keys 0x002a7064 /
   unz64local_getByte 0x002a70c0 are contiguous; globals
   unzGetGlobalInfo64 0x002a8018 / unzGetGlobalInfo 0x002a804c /
   unz64local_DosDateToTmuDate 0x002a8088 are contiguous; unztell
   0x002a9890 / unztell64 0x002a98cc / unzeof 0x002a9914 are
   contiguous. Anchored definitions
   VA-ordered (update_keys 0x002a6fd0..decrypt_byte 0x002a9ce0):
   decrypt_byte's bound row 0x002a9ce0 is the zip.c FILE twin
   (zip.c locals 0x002a9ce0..), so it sits last by VA as the unz
   decrypt helper shared shape; the unzip.c FILE decrypt_byte twin at
   0x002a6f9c is a sourceless match-lib LIBRARY row (no source body
   here; rebrew-functions.toml 0x002a6f9c, EXACT, "minizip (zlib
   1.2.11)"). Signature here is the zip.c
   twin bound form (int + unsigned long tab); unzip.c FILE twin is
   unsigned char + unsigned int tab per _ZL12decrypt_bytePmPKj -- do not
   fix to that form or the 0x002a9ce0 row breaks. */

typedef unsigned long uLong;
typedef uint64_t ZPOS64_T;
typedef void *unzFile;

/* .rodata global (.symtab: unz_copyright @0x6154d4, 81B, sec 15). */
const char unz_copyright[] = " unzip 1.01 Copyright 1998-2004 Gilles Vollant - http://www.winimage.com/zLibDll";

#define UNZ_OK (0)
#define UNZ_END_OF_LIST_OF_FILE (-100)
#define UNZ_PARAMERROR (-102)

typedef struct tm_unz_s {
    unsigned int tm_sec;
    unsigned int tm_min;
    unsigned int tm_hour;
    unsigned int tm_mday;
    unsigned int tm_mon;
    unsigned int tm_year;
} tm_unz;

typedef struct unz_global_info64_s {
    ZPOS64_T number_entry;
    uLong size_comment;
} unz_global_info64;

typedef struct unz_global_info_s {
    uLong number_entry;
    uLong size_comment;
} unz_global_info;

typedef struct unz64_file_pos_s {
    ZPOS64_T pos_in_zip_directory;
    ZPOS64_T num_of_file;
} unz64_file_pos;

/* file_in_zip64_read_info: stream (z_stream) at +0x00, inflate
   state-pointer layout per zlib z_stream (next_in +0x00 ..
   state +0x34); total_out word at +0x18 is read by unztell
   (0x002a9890). Fields below keep every binary-verified offset:
   pos_in_zipfile +0x40 (unzGetCurrentFileZStreamPos64 sum),
   total_out_64 +0x68 (unztell64), rest_read_uncompressed +0x80
   (unzeof), byte_before_the_zipfile +0xc0. Unused spans between
   them are evidenced only as spacing in this TU's accesses, so
   they stay as named reserved spans, not guessed upstream names. */
typedef struct file_in_zip64_read_info_s {
    uint8_t reserved_stream_prefix[0x18]; /* +0x00..0x17: z_stream head */
    uLong total_out_32; /* stream.total_out at +0x18 */
    uint8_t reserved_stream_tail[0x24]; /* +0x1c..0x3f */
    ZPOS64_T pos_in_zipfile; /* +0x40 */
    uint8_t reserved_after_pos[0x20]; /* +0x48..0x67 */
    ZPOS64_T total_out_64; /* +0x68 */
    uint8_t reserved_after_total64[0x10]; /* +0x70..0x7f */
    ZPOS64_T rest_read_uncompressed; /* +0x80 */
    uint8_t reserved_after_rest[0x38]; /* +0x88..0xbf */
    ZPOS64_T byte_before_the_zipfile; /* +0xc0 */
} file_in_zip64_read_info_s;

/* unz_file_info64: embedded cur_file_info at unz64_s +0x80.
   Offset evidence (same FILE block): unzSetOffset64 (0x002a9c38)
   add.w #128 / #216 passes +0x80 (cur_file_info) and +0xd8
   (cur_file_info_internal) to unz64local_GetCurrentFileInfoInternal
   (0x002a8164), which memcpy's 0x58B to the first out-param;
   unzGoToNextFile (0x002a89f0) at 0x002a8a56 loads uLong words at
   +0xa8/+0xac/+0xb0, adds 46, adds pos_in_central_dir (+0x58) and
   stores back to +0x58 -- i.e. size_filename/size_extrafield/
   size_comment (central-header fixed part 46 + the three sizes),
   matching the canonical zip.c twin layout (sizeof 0x58). The
   former central_dir_offset ZPOS64 at +0xa8 overlapped
   central_dir_size at +0xac; replaced by this embedded type. */
typedef struct unz_file_info64_s {
    uint8_t reserved_head[0x28]; /* +0x00..0x27 vs cur_file_info */
    uLong size_filename; /* +0x28 (abs +0xa8) */
    uLong size_extrafield; /* +0x2c (abs +0xac) */
    uLong size_comment; /* +0x30 (abs +0xb0) */
    uint8_t reserved_tail[0x24]; /* +0x34..0x57 */
} unz_file_info64;

/* unz64_s: zfile_func +0x00 (0x38, copied by fill_fopen64_filefunc
   in unzOpenInternal 0x002a798c), gi at +0x38 (unzGetGlobalInfo64
   ldmia 16B at +0x38), num_file +0x50 / pos_in_central_dir +0x58
   (unzGetFilePos64), current_file_ok +0x60, cur_file_info +0x80
   (0x58; see unz_file_info64), cur_file_info_internal passed at
   +0xd8 (unzSetOffset64 0x002a9c72, unzGoToNextFile 0x002a8a96;
   only its first word precedes pfile_in_zip_read in this binary),
   pfile_in_zip_read at +0xe0 (unzClose ldr [this,#224]),
   isOpen at +0xe8 (unzOpenInternal str.w [this,#232]). */
typedef struct unz64_s {
    uint8_t reserved_zfile_func[0x38]; /* +0x00: unz_filefunc64_def */
    unz_global_info64 gi; /* +0x38: number_entry (8B), +0x40: size_comment (4B) */
    uint8_t reserved_after_gi[0x08]; /* +0x48..0x4f */
    ZPOS64_T num_file; /* +0x50 */
    ZPOS64_T pos_in_central_dir; /* +0x58 */
    ZPOS64_T current_file_ok; /* +0x60 */
    uint8_t reserved_after_current_file_ok[0x18]; /* +0x68..0x7f */
    unz_file_info64 cur_file_info; /* +0x80 (0x58) */
    uint8_t reserved_cur_file_info_internal[0x08]; /* +0xd8..0xdf */
    file_in_zip64_read_info_s *pfile_in_zip_read; /* +0xe0 */
    uint8_t reserved_after_curfile[0x04]; /* +0xe4..0xe7 (str.w in unzOpenInternal 0x002a7eb2) */
    int isOpen; /* +0xe8 */
} unz64_s;

/* Upstream minizip 1.01 filefunc64 signatures (zip.c twin layout;
   call_zopen64 @0x002acfe0 passes opaque/path/mode, getByte passes
   opaque/stream/buf/size + testerror opaque/stream). Typed slots
   replace void* stubs; offsets unchanged (all 4B slots). */
typedef void *(*unz_open_file_func)(void *opaque, const char *filename, int mode);
typedef unsigned long (*unz_read_file_func)(void *opaque, void *stream, void *buf, unsigned long size);
typedef unsigned long (*unz_write_file_func)(void *opaque, void *stream, const void *buf, unsigned long size);
typedef ZPOS64_T (*unz_tell_file_func)(void *opaque, void *stream);
typedef long (*unz_seek_file_func)(void *opaque, void *stream, ZPOS64_T offset, int origin);
typedef int (*unz_close_file_func)(void *opaque, void *stream);
typedef int (*unz_testerror_file_func)(void *opaque, void *stream);

typedef struct {
    unz_open_file_func zopen64_file;   /* +0x00 */
    unz_read_file_func zread_file;     /* +0x04 */
    unz_write_file_func zwrite_file;   /* +0x08 */
    unz_tell_file_func ztell64_file;   /* +0x0c */
    unz_seek_file_func zseek64_file;   /* +0x10 */
    unz_close_file_func zclose_file;   /* +0x14 */
    unz_testerror_file_func zerror_file; /* +0x18 */
    void *opaque;                      /* +0x1c */
} unz_filefunc64_def;

/* 32-bit compat slots: typed per ioapi.c sibling (canonical
   zlib_filefunc_def shapes): call_zopen64 @0x002acfe0 calls
   zopen32 (const char*), call_zseek64 @0x002ad020 calls zseek32
   (unsigned long offset), call_ztell64 @0x002ad088 calls ztell32
   (long); fill_.._from_filefunc32 @0x002ad0e4 copies them from the
   32-bit def. Same 4B slots/offsets as void*; no use in this TU
   beyond unz64local_getByte's zread/zerror dereference. */
typedef void *(*unz_open32_file_func)(void *opaque, const char *filename, int mode);
typedef long (*unz_tell32_file_func)(void *opaque, void *stream);
typedef long (*unz_seek32_file_func)(void *opaque, void *stream, unsigned long offset, int origin);
typedef struct {
    unz_filefunc64_def zfile_func64;
    unz_open32_file_func zopen32_file;
    unz_tell32_file_func ztell32_file;
    unz_seek32_file_func zseek32_file;
} unz_filefunc64_32_def;

// ADDRESS: FIRMWAREEXE 0x002a6fd0
int update_keys(unsigned long *pkeys, const unsigned long *pcrc_32_tab, int c)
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

// ADDRESS: FIRMWAREEXE 0x002a70c0
int unz64local_getByte(const unz_filefunc64_32_def *pzlib_filefunc_def, void *filestream, int *pi)
{
    unsigned char c;
    int err = (int)(*(pzlib_filefunc_def->zfile_func64.zread_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream, &c, 1);
    if (err == 1) {
        *pi = (int)c;
        return 0;
    } else {
        if ((*(pzlib_filefunc_def->zfile_func64.zerror_file))(pzlib_filefunc_def->zfile_func64.opaque, filestream))
            return -1;
        else
            return 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a740c
int strcmpcasenosensitive_internal(const char *fileName1, const char *fileName2)
{
    for (;;) {
        char c1 = *(fileName1++);
        char c2 = *(fileName2++);
        if ((c1 >= 'a') && (c1 <= 'z'))
            c1 -= 0x20;
        if ((c2 >= 'a') && (c2 <= 'z'))
            c2 -= 0x20;
        if (c1 == '\0')
            return ((c2 == '\0') ? 0 : -1);
        if (c2 == '\0')
            return 1;
        if (c1 < c2)
            return -1;
        if (c1 > c2)
            return 1;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a8018
int unzGetGlobalInfo64(unzFile file, unz_global_info64 *pglobal_info)
{
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    *pglobal_info = s->gi;
    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a804c
int unzGetGlobalInfo(unzFile file, unz_global_info *pglobal_info32)
{
    unz64_s *s;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pglobal_info32->number_entry = (uLong)s->gi.number_entry;
    pglobal_info32->size_comment = s->gi.size_comment;
    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a8088
void unz64local_DosDateToTmuDate(ZPOS64_T ulDosDate, tm_unz *ptm)
{
    ZPOS64_T uDate;
    uDate = (ZPOS64_T)(ulDosDate >> 16);
    ptm->tm_mday = (unsigned int)(uDate & 0x1f);
    ptm->tm_mon = (unsigned int)((((uDate) & 0x1E0) / 0x20) - 1);
    ptm->tm_year = (unsigned int)(((uDate & 0x0FE00) / 0x0200) + 1980);

    ptm->tm_hour = (unsigned int)((ulDosDate & 0xF800) / 0x800);
    ptm->tm_min = (unsigned int)((ulDosDate & 0x7E0) / 0x20);
    ptm->tm_sec = (unsigned int)(2 * (ulDosDate & 0x1f));
}

// ADDRESS: FIRMWAREEXE 0x002a8c38
int unzGetFilePos64(unzFile file, unz64_file_pos *file_pos)
{
    unz64_s *s;

    if (file == NULL || file_pos == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    if (!s->current_file_ok)
        return UNZ_END_OF_LIST_OF_FILE;

    file_pos->pos_in_zip_directory = s->pos_in_central_dir;
    file_pos->num_of_file = s->num_file;

    return UNZ_OK;
}

// ADDRESS: FIRMWAREEXE 0x002a9448
ZPOS64_T unzGetCurrentFileZStreamPos64(unzFile file)
{
    unz64_s *s = (unz64_s *)file;
    if (file == NULL)
        return 0;
    file_in_zip64_read_info_s *pfile_in_zip_read_info = s->pfile_in_zip_read;
    if (pfile_in_zip_read_info == NULL)
        return 0;
    return pfile_in_zip_read_info->pos_in_zipfile + pfile_in_zip_read_info->byte_before_the_zipfile;
}

// ADDRESS: FIRMWAREEXE 0x002a9890
long unztell(unzFile file)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;

    if (pfile_in_zip_read_info == NULL)
        return UNZ_PARAMERROR;

    return (long)pfile_in_zip_read_info->total_out_32;
}

// ADDRESS: FIRMWAREEXE 0x002a98cc
ZPOS64_T unztell64(unzFile file)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    if (file == NULL)
        return (ZPOS64_T)-1;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;

    if (pfile_in_zip_read_info == NULL)
        return (ZPOS64_T)-1;

    return pfile_in_zip_read_info->total_out_64;
}

// ADDRESS: FIRMWAREEXE 0x002a9914
int unzeof(unzFile file)
{
    unz64_s *s;
    file_in_zip64_read_info_s *pfile_in_zip_read_info;
    if (file == NULL)
        return UNZ_PARAMERROR;
    s = (unz64_s *)file;
    pfile_in_zip_read_info = s->pfile_in_zip_read;

    if (pfile_in_zip_read_info == NULL)
        return UNZ_PARAMERROR;

    if (pfile_in_zip_read_info->rest_read_uncompressed == 0)
        return 1;
    else
        return 0;
}

// ADDRESS: FIRMWAREEXE 0x002a9ce0
// SYMBOL: decrypt_byte
// Bound-row home is zip.c FILE twin (see TU header); unzip.c FILE twin
// 0x002a6f9c is match-lib. Last by VA (0x002a9ce0 is the highest
// anchored VA in this TU).
int decrypt_byte(unsigned long *pkeys, const unsigned long *pcrc_32_tab)
{
    unsigned temp;
    temp = ((unsigned)(*(pkeys + 2)) & 0xffff) | 2;
    return (int)(((temp * (temp ^ 1)) >> 8) & 0xff);
}

