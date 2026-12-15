#include <stddef.h>
#include <stdint.h>

// minizip ioapi.c LIBRARY TU (zlib 1.2.11 contrib/minizip, -O0 per
// rebrew-functions.toml): the four call_*/fill_* bodies below verify
// EXACT from here (0x002acfe0..0x002ad0e4, 62/102/90/108B) and their
// toml rows are kind=LIBRARY, note="minizip (ioapi.c)". Keep LIBRARY;
// note call_ztell64 guards on zseek64_file (not ztell64_file) and
// fill_* assigns zerror_file twice — both verified EXACT as written
// in stock, do not "fix" to upstream spelling (breaks byte match).
// bind/rebind rows only via rebrew CLI, never by hand-editing the toml
// (cf. lib_batch7_zlib_minizip.c wrappers for the *_file_func group).
// Consolidation re-planned 2026-12-15 (this lane, planner-verified):
// `tools/cpp_elf_import.py consolidate` (with --rebrew-toml) plans
// ioapi.c -> ioapi.c conflict-free (16/16 matched, 1202B, single
// -O0 cflags variant, movable 12 in lib_batch7_zlib_minizip.c:
// fopen_file_func @0x2ad150 .. fill_fopen64_filefunc @0x2ad438;
// already home here 4). Copying those 12 bodies in would duplicate
// their bound VAs while the sibling anchors stay, and rehome
// dry-run for 0x002ad150 -> ioapi.c is refused ("does not define
// fopen_file_func", rebrew 6.154.0 via .venv) until the bodies
// exist here, so the 12 stay in lib_batch7_zlib_minizip.c until a
// toml-scoped lane rehomes per VA. No VA moved; bodies unchanged;
// verified 4/4 EXACT (rebrew test --no-promote).

typedef uint64_t ZPOS64_T;
typedef void *(*open_file_func)(void *opaque, const char *filename, int mode);
typedef void *(*open64_file_func)(void *opaque, const void *filename, int mode);
typedef long (*tell_file_func)(void *opaque, void *stream);
typedef ZPOS64_T (*tell64_file_func)(void *opaque, void *stream);
typedef long (*seek_file_func)(void *opaque, void *stream, unsigned long offset, int origin);
typedef long (*seek64_file_func)(void *opaque, void *stream, ZPOS64_T offset, int origin);
typedef unsigned long (*read_file_func)(void *opaque, void *stream, void *buf, unsigned long size);
typedef unsigned long (*write_file_func)(void *opaque, void *stream, const void *buf, unsigned long size);
typedef int (*close_file_func)(void *opaque, void *stream);
typedef int (*error_file_func)(void *opaque, void *stream);

typedef struct zlib_filefunc_def_s {
    open_file_func zopen_file;
    read_file_func zread_file;
    write_file_func zwrite_file;
    tell_file_func ztell_file;
    seek_file_func zseek_file;
    close_file_func zclose_file;
    error_file_func zerror_file;
    void *opaque;
} zlib_filefunc_def;

typedef struct zlib_filefunc64_def_s {
    open64_file_func zopen64_file;
    read_file_func zread_file;
    write_file_func zwrite_file;
    tell64_file_func ztell64_file;
    seek64_file_func zseek64_file;
    close_file_func zclose_file;
    error_file_func zerror_file;
    void *opaque;
} zlib_filefunc64_def;

typedef struct zlib_filefunc64_32_def_s {
    zlib_filefunc64_def zfile_func64;
    /* minizip 1.2.11 (contrib/minizip/ioapi.h): 32-bit fallbacks. */
    open_file_func zopen32_file;
    tell_file_func ztell32_file;
    seek_file_func zseek32_file;
} zlib_filefunc64_32_def;

// ADDRESS: FIRMWAREEXE 0x002acfe0
// SYMBOL: call_zopen64
void *call_zopen64(const zlib_filefunc64_32_def *pfilefunc, const void *filename, int mode)
{
    if (pfilefunc->zfile_func64.zopen64_file != NULL)
        return (*(pfilefunc->zfile_func64.zopen64_file))(pfilefunc->zfile_func64.opaque, filename, mode);
    else
        return (*(pfilefunc->zopen32_file))(pfilefunc->zfile_func64.opaque, (const char *)filename, mode);
}

// ADDRESS: FIRMWAREEXE 0x002ad020
// SYMBOL: call_zseek64
long call_zseek64(const zlib_filefunc64_32_def *pfilefunc, void *filestream, ZPOS64_T offset, int origin)
{
    if (pfilefunc->zfile_func64.zseek64_file != NULL)
        return (*(pfilefunc->zfile_func64.zseek64_file))(pfilefunc->zfile_func64.opaque, filestream, offset, origin);
    else {
        unsigned long offsetTruncated = (unsigned long)offset;
        if (offsetTruncated != offset)
            return -1;
        else
            return (*(pfilefunc->zseek32_file))(pfilefunc->zfile_func64.opaque, filestream, offsetTruncated, origin);
    }
}

// ADDRESS: FIRMWAREEXE 0x002ad088
// SYMBOL: call_ztell64
ZPOS64_T call_ztell64(const zlib_filefunc64_32_def *pfilefunc, void *filestream)
{
    if (pfilefunc->zfile_func64.zseek64_file != NULL)
        return (*(pfilefunc->zfile_func64.ztell64_file))(pfilefunc->zfile_func64.opaque, filestream);
    else {
        unsigned long tell_uLong = (*(pfilefunc->ztell32_file))(pfilefunc->zfile_func64.opaque, filestream);
        if (tell_uLong == (unsigned long)-1)
            return (ZPOS64_T)-1;
        else
            return tell_uLong;
    }
}

// ADDRESS: FIRMWAREEXE 0x002ad0e4
// SYMBOL: fill_zlib_filefunc64_32_def_from_filefunc32
void fill_zlib_filefunc64_32_def_from_filefunc32(zlib_filefunc64_32_def *p_filefunc64_32, const zlib_filefunc_def *p_filefunc32)
{
    p_filefunc64_32->zfile_func64.zopen64_file = NULL;
    p_filefunc64_32->zopen32_file = p_filefunc32->zopen_file;
    p_filefunc64_32->zfile_func64.zerror_file = p_filefunc32->zerror_file;
    p_filefunc64_32->zfile_func64.zread_file = p_filefunc32->zread_file;
    p_filefunc64_32->zfile_func64.zwrite_file = p_filefunc32->zwrite_file;
    p_filefunc64_32->zfile_func64.ztell64_file = NULL;
    p_filefunc64_32->zfile_func64.zseek64_file = NULL;
    p_filefunc64_32->zfile_func64.zclose_file = p_filefunc32->zclose_file;
    p_filefunc64_32->zfile_func64.zerror_file = p_filefunc32->zerror_file;
    p_filefunc64_32->zfile_func64.opaque = p_filefunc32->opaque;
    p_filefunc64_32->zseek32_file = p_filefunc32->zseek_file;
    p_filefunc64_32->ztell32_file = p_filefunc32->ztell_file;
}
