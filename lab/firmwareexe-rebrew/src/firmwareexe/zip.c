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

// ADDRESS: FIRMWAREEXE 0x002a9fe8
// SYMBOL: init_linkedlist
void init_linkedlist(linkedlist_data *ll)
{
    ll->first_block = ll->last_block = NULL;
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
