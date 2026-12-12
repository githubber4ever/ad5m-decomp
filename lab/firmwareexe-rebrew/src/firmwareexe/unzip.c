#include <stddef.h>
#include <stdint.h>

typedef unsigned long uLong;
typedef uint64_t ZPOS64_T;
typedef void *unzFile;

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

typedef struct file_in_zip64_read_info_s {
    uint8_t pad0[0x18];
    uLong total_out_32; /* stream.total_out at +0x18 */
    uint8_t pad1[0x24];
    ZPOS64_T pos_in_zipfile; /* +0x40 */
    uint8_t pad2[0x20];
    ZPOS64_T total_out_64; /* +0x68 */
    uint8_t pad3[0x10];
    ZPOS64_T rest_read_uncompressed; /* +0x80 */
    uint8_t pad4[0x38];
    ZPOS64_T byte_before_the_zipfile; /* +0xc0 */
} file_in_zip64_read_info_s;

typedef struct unz64_s {
    uint8_t pad0[0x38];
    unz_global_info64 gi; /* +0x38: number_entry (8B), +0x40: size_comment (4B) */
    uint8_t pad1[0x08];
    ZPOS64_T num_file; /* +0x50 */
    ZPOS64_T pos_in_central_dir; /* +0x58 */
    ZPOS64_T current_file_ok; /* +0x60 */
    uint8_t pad2[0x78];
    file_in_zip64_read_info_s *pfile_in_zip_read; /* +0xe0 */
} unz64_s;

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
int decrypt_byte(unsigned long *pkeys, const unsigned long *pcrc_32_tab)
{
    unsigned temp;
    (void)pcrc_32_tab;
    temp = ((unsigned)(*(pkeys + 2)) & 0xffff) | 2;
    return (int)(((temp * (temp ^ 1)) >> 8) & 0xff);
}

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

typedef unsigned long (*unz_read_file_func)(void *opaque, void *stream, void *buf, unsigned long size);
typedef int (*unz_testerror_file_func)(void *opaque, void *stream);

typedef struct {
    void *zopen64_file;
    unz_read_file_func zread_file;
    void *zwrite_file;
    void *ztell64_file;
    void *zseek64_file;
    void *zclose_file;
    unz_testerror_file_func zerror_file;
    void *opaque;
} unz_filefunc64_def;

typedef struct {
    unz_filefunc64_def zfile_func64;
    void *zopen32_file;
    void *ztell32_file;
    void *zseek32_file;
} unz_filefunc64_32_def;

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
