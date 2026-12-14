#include <stddef.h>
#include <stdint.h>

typedef uint64_t ZPOS64_T;

typedef struct linkedlist_data_s {
    void *first_block;
    void *last_block;
} linkedlist_data;

typedef unsigned long (*zip_read_file_func)(void *opaque, void *stream, void *buf, unsigned long size);
typedef unsigned long (*zip_write_file_func)(void *opaque, void *stream, const void *buf, unsigned long size);
typedef int (*zip_error_file_func)(void *opaque, void *stream);

typedef struct {
    void *zopen64_file;
    zip_read_file_func zread_file;
    zip_write_file_func zwrite_file;
    void *ztell64_file;
    void *zseek64_file;
    void *zclose_file;
    zip_error_file_func zerror_file;
    void *opaque;
} zip_filefunc64_def;

typedef struct {
    zip_filefunc64_def zfile_func64;
    void *zopen32_file;
    void *ztell32_file;
    void *zseek32_file;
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
typedef unsigned long uLong;

typedef struct zlib_filefunc_def_s {
    void *zopen_file;
    void *zread_file;
    void *zwrite_file;
    void *ztell_file;
    void *zseek_file;
    void *zclose_file;
    void *zerror_file;
    void *opaque;
} zlib_filefunc_def;

typedef struct unz_filefunc64_def_s {
    void *zopen64_file;
    void *zread_file;
    void *zwrite_file;
    void *ztell64_file;
    void *zseek64_file;
    void *zclose_file;
    void *zerror_file;
    void *opaque;
} unz_filefunc64_def;

typedef struct unz_filefunc64_32_def_s {
    unz_filefunc64_def zfile_func64;
    void *zopen32_file;
    void *ztell32_file;
    void *zseek32_file;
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
 * tm_unz in unzip.c twin, identical layout)). Only the first 0x08 of
 * cur_file_info_internal precede pfile_in_zip_read at +0xe0
 * (unzClose ldr [this,#224]) and isOpen at +0xe8 (unzOpenInternal
 * str.w [this,#232]); sizeof 0xf0. Previous 0x40 tail made
 * sizeof 0x118. This TU's bodies only pass &cur_file_info (+0x80)
 * and &cur_file_info_internal (+0xd8), unchanged either way. */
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
 * +0x18/+0x20 as in unzip.c twin). Guards emit no code. */
_Static_assert(sizeof(unz_file_info64) == 0x58, "unz_file_info64 size");
_Static_assert(offsetof(unz_file_info64, size_filename) == 0x28, "size_filename +0x28");
_Static_assert(offsetof(unz_file_info64, size_extrafield) == 0x2c, "size_extrafield +0x2c");
_Static_assert(offsetof(unz_file_info64, size_comment) == 0x30, "size_comment +0x30");
_Static_assert(offsetof(unz_file_info64, modified_date) == 0x40, "modified_date +0x40");
typedef struct unz_file_info64_internal_s {
    uint8_t reserved[0x08]; /* +0xd8..0xdf in unz64_s; rest lives past isOpen in stock alloc */
} unz_file_info64_internal;
extern int unz64local_GetCurrentFileInfoInternal(unzFile file, unz_file_info64 *pfile_info, unz_file_info64_internal *pfile_info_internal, char *szFileName, unsigned long fileNameBufferSize, void *extraField, unsigned long extraFieldBufferSize, char *szComment, unsigned long commentBufferSize);

typedef struct file_in_zip64_read_info_s file_in_zip64_read_info_s;
typedef struct unz64_s {
    uint8_t reserved_zfile_func[0x38]; /* +0x00: unz_filefunc64_def */
    unz_global_info64 gi;              /* +0x38 */
    uint8_t reserved_after_gi[0x08];   /* +0x48..0x4f (ARM 8-align pads gi 0x38..0x47) */
    ZPOS64_T num_file;                 /* +0x50 */
    ZPOS64_T pos_in_central_dir;       /* +0x58 */
    ZPOS64_T current_file_ok;          /* +0x60 */
    uint8_t reserved_after_current_file_ok[0x18]; /* +0x68..0x7f */
    unz_file_info64 cur_file_info;     /* +0x80 (0x58) */
    unz_file_info64_internal cur_file_info_internal; /* +0xd8 (0x08 here) */
    file_in_zip64_read_info_s *pfile_in_zip_read;    /* +0xe0 */
    int is_started;                        /* +0xe4 (unzip.c twin: zeroed
                                              unzOpenInternal 0x002a7eb2, set in
                                              unzOpenCurrentFile3 0x002a93c8) */
    int isOpen;                        /* +0xe8 */
} unz64_s;

_Static_assert(offsetof(unz64_s, cur_file_info) == 0x80, "cur_file_info +0x80");
_Static_assert(offsetof(unz64_s, cur_file_info_internal) == 0xd8, "cur_file_info_internal +0xd8");
_Static_assert(offsetof(unz64_s, pfile_in_zip_read) == 0xe0, "pfile_in_zip_read +0xe0");
_Static_assert(offsetof(unz64_s, is_started) == 0xe4, "is_started +0xe4");
_Static_assert(offsetof(unz64_s, isOpen) == 0xe8, "isOpen +0xe8");
_Static_assert(sizeof(unz64_s) == 0xf0, "unz64_s size (truncated at isOpen in this twin)");

/* TU layout: minizip zip.c+unzip.c fragments, -O0 (toml rows). Bodies in binary
 * VA order (unzip.c FILE block 0x002a7ef8..0x002a9c38 first, then zip.c FILE
 * block 0x002a9d14..0x002aa3f0). unzOpen2/unzOpen2_64/unzSetOffset64 are
 * upstream unzip.c; they stay here because unzip.c is outside this run's
 * allowed paths (no cross-file rebind possible), grouped at their true VA
 * position instead of trailing the zip.c bodies.
 * Attribution: all 13 bodies are LIBRARY (zlib 1.2.11 contrib/minizip,
 * third_party/zlib/contrib/minizip/{unzip.c,zip.c}), never FUNCTION/GAME.
 * Toml rows 0x002a7ef8/0x002a7f3c/0x002a9c38 (source=zip.c, no kind/symbol/
 * file) and 0x002a9da8 (size+cflags only) are incomplete: rebind via
 * `rebrew source binding rebind <va> src/firmwareexe/zip.c --name <sym>`
 * (or `rebrew test` promote after register) to file=zip.c kind=LIBRARY. */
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

// ADDRESS: FIRMWAREEXE 0x002a9d14
// SYMBOL: update_keys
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

// ADDRESS: FIRMWAREEXE 0x002a9da8
// SYMBOL: init_keys
void init_keys(const char *password, unsigned long *keys, const unsigned long *pcrc_32_tab)
{
    keys[0] = 0x12345678UL;
    keys[1] = 0x23456789UL;
    keys[2] = 0x34567890UL;
    while (*password) {
        update_keys(keys, pcrc_32_tab, (unsigned char)*password);
        password++;
    }
}

// ADDRESS: FIRMWAREEXE 0x002a9fe8
// SYMBOL: init_linkedlist
void init_linkedlist(linkedlist_data *ll)
{
    ll->first_block = ll->last_block = NULL;
}

// ADDRESS: FIRMWAREEXE 0x002aa128
// SYMBOL: zip64local_putValue
int zip64local_putValue(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, ZPOS64_T x, int nbByte)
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
void zip64local_putValue_inmemory(void *dest, ZPOS64_T x, int nbByte)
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
unsigned long zip64local_TmzDateToDosDate(const tm_zip *ptm)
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
int zip64local_getByte(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, int *pi)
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
int zip64local_getShort(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, unsigned long *pX)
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
int zip64local_getLong(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, unsigned long *pX)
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
int zip64local_getLong64(const zip_filefunc64_32_def *pzlib_filefunc_def, void *filestream, ZPOS64_T *pX)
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

